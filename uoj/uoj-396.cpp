// UOJ #396 / NOI2018 D1T1 屠龙勇士
// 标准 IO（附件只有 ex_dragon*.in/.ans，无 grader.cpp 无 .h）
//
// 化简：
//   1) 每组数据独立：对每条龙按规则从多重集取剑 -> 得到该龙的 ATK_i，
//      取走后把奖励剑 c_i 放入。
//   2) 统一攻击 x 次必须满足：x*ATK_i ≡ a_i (mod p_i) 且 x*ATK_i >= a_i。
//      （后者必要：若 x*ATK_i < a_i，血量恒正、每次 +p_i 只会更大于 0，
//        永远碰不到 0。）
//   3) 单条龙 x*ATK_i - a_i = k*p_i  ->  g=gcd(ATK_i,p_i)，需 g | a_i，
//      化简为 x ≡ (a_i/g) * inv(ATK_i/g, p_i/g)  (mod p_i/g)。
//   4) EXCRT 合并（模数不互素，用 gcd 判可行 + 约分），最后取
//      >= L = max ceil(a_i/ATK_i) 的最小解。
//   题目保证 lcm(p_i) <= 1e12，但中间乘积用 __int128 防溢出。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <set>

typedef long long ll;
typedef __int128 lll;

// ---------- 快读 ----------
static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(ll &v) {  // 全部正数
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return true;
}

// ---------- 数论 ----------
static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}
static ll gcdll(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}
// gcd(a,m)==1；m==1 时返回 0（该同余式恒成立）
static ll inv_mod(ll a, ll m) {
    if (m == 1) return 0;
    a %= m; if (a < 0) a += m;
    ll x, y;
    exgcd(a, m, x, y);
    x %= m; if (x < 0) x += m;
    return x;
}
static inline ll mulmod(ll a, ll b, ll m) {
    if (m == 1) return 0;
    return (ll)((lll)(a % m) * (b % m) % m);
}

// EXCRT：维护 x ≡ R (mod M)，逐条并入 x ≡ r (mod m)
static bool merge1(ll &R, ll &M, ll r, ll m) {
    if (m == 1) return true;
    ll g = gcdll(M % m, m);               // gcd(M, m)
    ll diff = ((r - R) % m + m) % m;
    if (diff % g) return false;           // 不相容
    ll m1 = M / g, m2 = m / g;
    ll t = 0;
    if (m2 != 1) t = mulmod(diff / g, inv_mod(m1 % m2, m2), m2);
    ll newM = (ll)((lll)m1 * m);          // lcm(M, m)
    ll newR = (ll)(((lll)R + (lll)M * t) % newM);
    if (newR < 0) newR += newM;
    R = newR; M = newM;
    return true;
}

// ---------- 主逻辑 ----------
static const int MAXN = 100005;
static ll a[MAXN], p[MAXN], c[MAXN], sw[MAXN];
static ll ATK[MAXN];

int main() {
    ll T;
    if (!readInt(T)) return 0;
    while (T--) {
        ll n, m;
        readInt(n); readInt(m);
        for (ll i = 0; i < n; i++) readInt(a[i]);
        for (ll i = 0; i < n; i++) readInt(p[i]);
        for (ll i = 0; i < n; i++) readInt(c[i]);
        std::multiset<ll> s;
        for (ll i = 0; i < m; i++) { readInt(sw[i]); s.insert(sw[i]); }

        // 1) 贪心选剑
        for (ll i = 0; i < n; i++) {
            std::multiset<ll>::iterator it = s.upper_bound(a[i]);  // 第一个 > a_i
            if (it == s.begin()) {
                // 没有攻击力 <= a_i 的剑 → 取最小
                ATK[i] = *s.begin();
                s.erase(s.begin());
            } else {
                --it;                       // 最大的 <= a_i
                ATK[i] = *it;
                s.erase(it);
            }
            s.insert(c[i]);                 // 奖励剑入池
        }

        // 2) 逐条龙转同余式 + 下界
        ll R = 0, M = 1, L = 0;
        bool ok = true;
        for (ll i = 0; i < n; i++) {
            ll need = (a[i] + ATK[i] - 1) / ATK[i];   // ceil(a_i / ATK_i)
            if (need > L) L = need;
            ll g = gcdll(ATK[i], p[i]);
            if (a[i] % g != 0) { ok = false; break; }
            ll m2 = p[i] / g;
            ll r2 = mulmod((a[i] / g) % m2, inv_mod((ATK[i] / g) % m2, m2), m2);
            if (!merge1(R, M, r2, m2)) { ok = false; break; }
        }

        if (!ok) { printf("-1\n"); continue; }

        // 3) 取 >= L 的最小解
        ll ans;
        if (M == 1) {
            ans = L;
        } else {
            if (R >= L) ans = R;
            else {
                ll k = (L - R + M - 1) / M;
                ans = R + k * M;
            }
            if (ans == 0) ans = M;          // 防御（L>=1 时不会发生）
        }
        printf("%lld\n", ans);
    }
    return 0;
}
