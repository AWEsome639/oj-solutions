// LOJ 565 「LibreOJ Round #10」mathematican 的二进制
// 关键恒等式: 每次加 2^a 若把 a..a+k-1 的 1 变成 0、a+k 位 0->1，则
//   cost = k+1，popcount 变化 = 1-k  =>  cost = 2 - Δpopcount
// 于是总代价 = 2*(执行的操作数) - 最终 popcount。
//   E[总代价] = 2*Σp_i - E[popcount(最终数)]
// 最终数 = Σ_{执行} 2^{a_i}。按位从低到高做「进位分布」DP：
//   设 c_j 为进入第 j 位的进位, Y_j = 第 j 位上执行的操作数（泊松二项分布）
//   bit_j = (c_j + Y_j) mod 2,  c_{j+1} = floor((c_j+Y_j)/2)
//   P[bit_j=1] = Σ_{k odd} (P_j * Q_j)[k]，进位分布 = 同一次卷积的偶/奇下标归并
// 卷积用 NTT（小规模暴力），Q_j 用分治连乘得到。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MOD = 998244353, RT = 3;

static int pw(int a, long long b) {
    int r = 1;
    while (b) { if (b & 1) r = (ll)r * a % MOD; a = (ll)a * a % MOD; b >>= 1; }
    return r;
}
static void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = pw(RT, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j], v = (int)(wn * a[i + j + len / 2] % MOD);
                a[i + j] = (u + v < MOD) ? u + v : u + v - MOD;
                a[i + j + len / 2] = (u - v >= 0) ? u - v : u - v + MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (inv) {
        int ninv = pw(n, MOD - 2);
        for (int &x : a) x = (ll)x * ninv % MOD;
    }
}
static vector<int> conv(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return vector<int>();
    if (a.size() == 1) {
        vector<int> c(b.size());
        for (size_t i = 0; i < b.size(); i++) c[i] = (ll)a[0] * b[i] % MOD;
        return c;
    }
    if (b.size() == 1) {
        vector<int> c(a.size());
        for (size_t i = 0; i < a.size(); i++) c[i] = (ll)b[0] * a[i] % MOD;
        return c;
    }
    if ((ll)a.size() * b.size() <= 2000000LL) {
        vector<int> c(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); i++) {
            if (!a[i]) continue;
            for (size_t j = 0; j < b.size(); j++)
                c[i + j] = (c[i + j] + (ll)a[i] * b[j]) % MOD;
        }
        return c;
    }
    int n = 1;
    while (n < (int)a.size() + (int)b.size() - 1) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n); fb.resize(n);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (ll)fa[i] * fb[i] % MOD;
    ntt(fa, true);
    fa.resize(a.size() + b.size() - 1);
    return fa;
}
// Π (1-p_i + p_i x)
static vector<int> poissonPoly(const vector<int> &ps) {
    if (ps.empty()) return vector<int>(1, 1);
    vector<vector<int> > polys;
    polys.reserve(ps.size());
    for (int p : ps) {
        int q = (1 - p + MOD) % MOD;
        vector<int> f(2);
        f[0] = q; f[1] = p;
        polys.push_back(f);
    }
    while (polys.size() > 1) {
        vector<vector<int> > np;
        np.reserve((polys.size() + 1) / 2);
        for (size_t i = 0; i + 1 < polys.size(); i += 2) np.push_back(conv(polys[i], polys[i + 1]));
        if (polys.size() & 1) np.push_back(polys.back());
        polys.swap(np);
    }
    return polys[0];
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int> > atPos(n + 1);
    ll sumP = 0;
    for (int i = 0; i < m; i++) {
        int a, x, y;
        scanf("%d %d %d", &a, &x, &y);
        int p = (int)((ll)x % MOD * pw(y % MOD, MOD - 2) % MOD);
        if (a < 0) a = 0;
        if (a > n) a = n;
        atPos[a].push_back(p);
        sumP += p;
        if (sumP >= MOD) sumP -= MOD;
    }
    vector<int> P(1, 1);   // 进位分布
    ll Epop = 0;
    for (int j = 0; j <= n; j++) {
        vector<int> Q;
        if (atPos[j].empty()) { Q.assign(1, 1); }
        else Q = poissonPoly(atPos[j]);
        vector<int> W = conv(P, Q);
        // 第 j 位为 1 的概率 = 卷积奇数下标之和
        ll odd = 0;
        for (size_t k = 1; k < W.size(); k += 2) { odd += W[k]; if (odd >= MOD) odd -= MOD; }
        Epop += odd;
        if (Epop >= MOD) Epop -= MOD;
        // 新进位分布
        vector<int> P2((W.size() + 1) / 2, 0);
        for (size_t k = 0; k < W.size(); k++) {
            int idx = (int)(k >> 1);
            int v = P2[idx] + W[k];
            if (v >= MOD) v -= MOD;
            P2[idx] = v;
        }
        P.swap(P2);
        while (P.size() > 1 && P.back() == 0) P.pop_back();
    }
    // 高位的收尾：没有新操作，只有进位右移
    while (P.size() > 1) {
        ll odd = 0;
        for (size_t k = 1; k < P.size(); k += 2) { odd += P[k]; if (odd >= MOD) odd -= MOD; }
        Epop += odd;
        if (Epop >= MOD) Epop -= MOD;
        vector<int> P2((P.size() + 1) / 2, 0);
        for (size_t k = 0; k < P.size(); k++) {
            int idx = (int)(k >> 1);
            int v = P2[idx] + P[k];
            if (v >= MOD) v -= MOD;
            P2[idx] = v;
        }
        P.swap(P2);
        while (P.size() > 1 && P.back() == 0) P.pop_back();
    }
    ll ans = (2 * sumP % MOD - Epop % MOD) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
