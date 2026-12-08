// LibreOJ #6053 简单的函数
// f(1)=1, f(p^c)=p xor c, f 对互质乘积可乘  =>  f 是积性函数。
// 求 S(n) = sum_{i=1}^n f(i) mod 1e9+7, n <= 1e10。
//
// 关键观察：奇数质数 p 有 p xor 1 = p-1；p=2 时 2 xor 1 = 3 = (2-1)+2。
// 于是 sum_{p<=x} f(p) = sum_{p<=x} p - pi(x) + 2*[x>=2]。
// 用 Min_25 筛：先筛出 g = sum primes, h = pi，再递归按最小质因子分块。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MOD = 1000000007;
static const int INV2 = 500000004;   // 2 的逆元 (1e9+7 为质数)
static const int MAXV = 200105;      // >= 2*sqrt(1e10)+10

static ll n;
static int sq;

static ll w[MAXV];        // 所有不同的 floor(n/i)，从大到小
static int m;
static int id1[MAXV], id2[MAXV];
static ll g[MAXV], h[MAXV];  // g: 质数和, h: 质数个数（均 mod）
static int prime[MAXV], pcnt;
static ll sp[MAXV];          // 前 j 个质数之和 mod
static bool comp[MAXV];

static inline int getid(ll x) { return x <= (ll)sq ? id1[x] : id2[n / x]; }

// S(x, y) = sum_{2<=i<=x, i 的最小质因子 >= prime[y]} f(i)
static ll S(ll x, int y) {
    if (x < 2) return 0;
    if (y <= pcnt && (ll)prime[y] > x) return 0;
    int k = getid(x);
    // sum_{prime[y] <= p <= x} f(p) = (sum p) - pi + 2*[y==1]
    ll ans = (g[k] - sp[y - 1] + MOD) % MOD;
    ans = (ans - (h[k] - (ll)(y - 1) % MOD + MOD) % MOD + MOD) % MOD;
    if (y == 1) ans = (ans + 2) % MOD;
    for (int j = y; j <= pcnt; j++) {
        ll p = prime[j];
        if (p * p > x) break;
        ll pe = p;                          // p^e
        for (int e = 1; pe <= x / p; e++) { // 保证 p^(e+1) <= x
            ll fp = (p ^ (ll)e) % MOD;      // f(p^e)
            ll fp1 = (p ^ (ll)(e + 1)) % MOD; // f(p^(e+1))
            ll sub = S(x / pe, j + 1);
            ans = (ans + fp * sub % MOD + fp1) % MOD;
            pe *= p;
        }
    }
    return ans;
}

int main() {
    if (scanf("%lld", &n) != 1) return 0;

    sq = (int)sqrt((double)n);
    while ((ll)(sq + 1) * (sq + 1) <= n) sq++;
    while ((ll)sq * sq > n) sq--;

    // 1) 拆出所有不同的 floor(n/i)
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        w[++m] = n / l;
    }
    for (int k = 1; k <= m; k++) {
        if (w[k] <= (ll)sq) id1[w[k]] = k;
        else id2[n / w[k]] = k;
    }

    // 2) 初始化：g = sum_{i=2}^{w} i, h = w-1
    for (int k = 1; k <= m; k++) {
        ll low = w[k] % MOD, high = (w[k] + 1) % MOD;
        g[k] = (low * high % MOD * INV2 % MOD - 1 + MOD) % MOD;
        h[k] = (w[k] - 1) % MOD;
    }

    // 3) 线性筛出 <= min(n, 2*sqrt(n)+10) 的质数（多筛一点，供递归取 prime[y]）
    ll lim = min(n, 2LL * sq + 10);
    for (int i = 2; i <= (int)lim; i++) {
        if (!comp[i]) {
            prime[++pcnt] = i;
            sp[pcnt] = (sp[pcnt - 1] + i) % MOD;
        }
        for (int j = 1; j <= pcnt && (ll)i * prime[j] <= lim; j++) {
            comp[i * prime[j]] = true;
            if (i % prime[j] == 0) break;
        }
    }

    // 4) Min_25 主体：把 g,h 从"整数和/个数"筛成"质数和/质数个数"
    for (int j = 1; j <= pcnt; j++) {
        ll p = prime[j];
        if (p * p > n) break;
        ll pp = p * p;
        for (int k = 1; k <= m && w[k] >= pp; k++) {
            int t = getid(w[k] / p);
            g[k] = (g[k] - p % MOD * ((g[t] - sp[j - 1] + MOD) % MOD) % MOD + MOD) % MOD;
            h[k] = (h[k] - ((h[t] - (ll)(j - 1) % MOD + MOD) % MOD) + MOD) % MOD;
        }
    }

    // 5) 递归求和，补上 f(1)=1
    ll ans = (S(n, 1) + 1) % MOD;
    printf("%lld\n", ans);
    return 0;
}
