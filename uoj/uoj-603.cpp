// UOJ #603 【WC2021】斐波那契
// 路线：F_p = a*f_{p-1} + b*f_p，先除 gcd(a,b,m) 归约，再令
//   u=gcd(a',m'), v=gcd(b',m'), m''=m'/(uv)，
// 则原同余式 <=> a''/b'' == f_p/f_{p-1} (mod m'')。
// 对 m 的每个约数 d 把 (u_p,v_p,f_p/f_{p-1}) -> 最小 p 打进哈希表；
// 询问时算 (u,v,a''/b'') 直接查表。
// 复杂度：O(sum_{d|m} pi(d) * log d + n log m)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <chrono>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

/* ---------------- fast input (stdin only) ---------------- */
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) abort();               // 输入被截断：不静默当 0
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    int x = 0, cnt = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
        if (++cnt > 9) abort();         // 超出 int 约定范围
    }
    return x * s;
}

/* ---------------- hashing ---------------- */
static inline ull splitmix(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
struct H {
    size_t operator()(ull x) const {
        static const ull S =
            (ull)chrono::steady_clock::now().time_since_epoch().count();
        return (size_t)splitmix(x + S);
    }
};

/* ---------------- number theory ---------------- */
static inline ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

// gcd = 1 时求 a^{-1} mod p (p >= 1)
static ll invmod(ll a, ll p) {
    ll r = p, nr = a % p;
    ll t = 0, nt = 1;              // t 始终是 a 的系数
    while (nr) {
        ll q = r / nr;
        ll tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (r != 1) abort();           // 不可逆：内部不变量被破坏
    t %= p;
    if (t < 0) t += p;
    return t;
}

static inline ull packKey(ll u, ll v, ll w) {   // 每项 < 2^17
    return ((ull)u << 34) | ((ull)v << 17) | (ull)w;
}

/* ---------------- main ---------------- */
int n, m;
static vector<int> qa, qb;              // 归约后的 a'', b''
static vector<int> qans;
static vector<vector<int> > bucket;     // 按 m' 分组

int main() {
    n = readInt();
    m = readInt();
    if (n < 1 || m < 1) abort();

    qa.assign(n, 0);
    qb.assign(n, 0);
    qans.assign(n, -1);
    bucket.assign(m + 1, vector<int>());
    vector<int> live;                   // 有询问的 m'

    for (int i = 0; i < n; i++) {
        int a = readInt(), b = readInt();
        if (a < 0 || a >= m || b < 0 || b >= m) abort();
        if (a == 0) { qans[i] = 0; continue; }   // F_0 = a = 0
        if (b == 0) { qans[i] = 1; continue; }   // F_1 = b = 0
        // F_p = a f_{p-1} + b f_p；换成 b <- m-b 得 a f_{p-1} == b f_p
        int nb = m - b;
        int g = (int)gcdll(gcdll(a, nb), m);
        int a2 = a / g, b2 = nb / g, d = m / g;
        qa[i] = a2; qb[i] = b2;
        if (bucket[d].empty()) live.push_back(d);
        bucket[d].push_back(i);
    }

    for (size_t z = 0; z < live.size(); z++) {
        int d = live[z];
        const vector<int>& qs = bucket[d];

        if (d == 1) {                   // 模 1 下恒成立
            for (size_t t = 0; t < qs.size(); t++) qans[qs[t]] = 0;
            continue;
        }

        unordered_map<ull, int, H> tab;
        tab.max_load_factor(0.7f);
        tab.reserve((size_t)2 * d + 16);

        ll x = 1, y = 0;                // (f_{p-1}, f_p) mod d
        int p = 0;
        for (;;) {
            ll u = gcdll(y, d);         // gcd(f_p, d)
            ll v = gcdll(x, d);         // gcd(f_{p-1}, d)
            ll m2 = (ll)d / (u * v);
            ll w = 0;
            if (m2 > 1) {
                ll A = (y / u) % m2;    // f_p/u
                ll B = (x / v) % m2;    // f_{p-1}/v
                ll iv = invmod(B, m2);  // 相邻两项互质 => B 可逆
                w = (ll)((__int128)A * iv % m2);
            }
            ull key = packKey(u, v, w);
            tab.emplace(key, p);        // 先到先得 => 最小 p

            ll nx = y, ny = x + y;
            if (ny >= d) ny -= d;       // x,y < d => x+y < 2d
            x = nx; y = ny; p++;
            if (x == 1 && y == 0) break;
            if (p > 12 * (ll)d + 100) abort();  // 周期上界失守
        }

        for (size_t t = 0; t < qs.size(); t++) {
            int idx = qs[t];
            ll a = qa[idx], b = qb[idx];
            ll u = gcdll(a, d), v = gcdll(b, d);
            if ((u * v) == 0 || (ll)d % (u * v) != 0) abort();
            ll m2 = (ll)d / (u * v);
            ll w = 0;
            if (m2 > 1) {
                ll A = (a / u) % m2;
                ll B = (b / v) % m2;
                ll iv = invmod(B, m2);
                w = (ll)((__int128)A * iv % m2);
            }
            unordered_map<ull, int, H>::iterator it = tab.find(packKey(u, v, w));
            if (it != tab.end()) qans[idx] = it->second;
        }
    }

    // 输出
    {
        string out;
        out.reserve((size_t)n * 7);
        char buf[16];
        for (int i = 0; i < n; i++) {
            int len = snprintf(buf, sizeof(buf), "%d\n", qans[i]);
            out.append(buf, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
