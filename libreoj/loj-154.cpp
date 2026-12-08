// LOJ-154 集合划分计数
// n <= 21, m <= 262144, 1 <= k <= n。给定集合族 F（每个 s_i 是一个非空子集，同一个值可出现多次，
// 视为不同的集合），求从 F 中选出 <= k 个集合，两两不交且并为全集 S 的方案数（mod 998244353）。
//
// 做法：子集卷积意义下的 exp_{<=k}。
//   记 a[T] = 值为 T 的集合个数。答案 = [z^|S|] exp_{<=k}(F)，在子集卷积意义下，S 取全集。
//   按 popcount 分层做 zeta（FMT），得到每个 mask 上的形式幂级数 f(z) = sum_i Z_i(mask) z^i，
//   且 f(0)=0。每个分量独立地求 g = sum_{j<=k} f^j/j!，取 z^n 的系数。
//   g 满足 g' = f'g - f' * f^k/k!，配合递推即可 O(n^2) 求一个分量。
//   最后对 mask 做容斥（莫比乌斯）：ans = sum_mask (-1)^{n-|mask|} [z^n] g_mask(z)。
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 21;

static int n, m, K, N;
static int* Z;                    // (n+1) * N，分层 zeta 结果

static int pw_inv[64], invfact[64], invnum[64];

static inline int addmod(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
static inline int submod(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mulmod(int a, int b) { return (int)((ll)a * b % MOD); }
static inline int powmod(int a, ll e) { int r = 1; while (e) { if (e & 1) r = mulmod(r, a); a = mulmod(a, a); e >>= 1; } return r; }

// f[0..n]，f[0]=0。求 g = sum_{j<=K} f^j/j! 的系数 g[0..n]，返回 g[n]。
// 同时算 h = f^K/K! 作为修正项。
static int f_[MAXN + 2], h_[MAXN + 2], g_[MAXN + 2];
static int tp_[MAXN + 2], tq_[MAXN + 2], tln_[MAXN + 2];

static void polyInv(const int* a, int* b, int deg) {
    // a[0] != 0，求 a 的逆到 deg 次
    int inv0 = powmod(a[0], MOD - 2);
    b[0] = inv0;
    for (int i = 1; i <= deg; i++) {
        ll s = 0;
        for (int j = 1; j <= i; j++) s += (ll)a[j] * b[i - j] % MOD;
        b[i] = (int)((MOD - s % MOD) * (ll)inv0 % MOD);
    }
}

static void polyLn(const int* a, int* res, int deg) {
    // a[0] != 0，res = ln a，res[0]=0
    polyInv(a, tp_, deg);
    // (a' * tp)[i-1] / i
    for (int i = 1; i <= deg; i++) {
        ll s = 0;
        for (int j = 1; j <= i; j++) s += (ll)j * a[j] % MOD * tp_[i - j] % MOD;
        res[i] = (int)(s % MOD * (ll)invnum[i] % MOD);
    }
    res[0] = 0;
}

static void polyExp(const int* a, int* res, int deg) {
    // a[0]=0，res = exp a
    res[0] = 1;
    for (int i = 1; i <= deg; i++) {
        ll s = 0;
        for (int j = 1; j <= i; j++) s += (ll)j * a[j] % MOD * res[i - j] % MOD;
        res[i] = (int)(s % MOD * (ll)invnum[i] % MOD);
    }
}

static int solveComponent() {
    // f_[0..n] 已知（f_[0]=0），K 为块数上界
    int i, j, d;
    // ---- 求 h_ = f^K / K! ----
    for (i = 0; i <= n; i++) h_[i] = 0;
    if (K == 0) {
        // 理论上不会出现（1<=k），保险
        h_[0] = 1;
    } else {
        int p = -1;
        for (i = 1; i <= n; i++) if (f_[i]) { p = i; break; }
        if (p < 0 || (ll)p * K > n) {
            // f^K 的最低次 >= p*K > n，截断后为 0
            for (i = 0; i <= n; i++) h_[i] = 0;
        } else if (f_[1] != 0) {
            // 用 ODE u' f = K u f' 递推 u = f^K
            static int u[MAXN + 2];
            int invf1 = powmod(f_[1], MOD - 2);      // 每个分量只算一次逆元
            for (i = 0; i <= n; i++) u[i] = 0;
            u[K] = powmod(f_[1], K);
            for (d = 1; d <= n; d++) {
                if (d == K) continue;
                ll lhs = 0, rhs = 0;
                // LHS_rest: sum_{b=2..d} (d-b+1) u[d-b+1] f[b]
                for (int b = 2; b <= d; b++) {
                    int ui = d - b + 1;
                    if (ui >= 1 && ui <= n && u[ui] && f_[b])
                        lhs = (lhs + (ll)(d - b + 1) * u[ui] % MOD * f_[b]) % MOD;
                }
                // RHS_rest: K * sum_{a+b=d, b>=1} u[a] (b+1) f[b+1]
                for (int a = 0; a <= d - 1; a++) {
                    int b = d - a;
                    if (b >= 1 && a <= n && b + 1 <= n && u[a] && f_[b + 1])
                        rhs = (rhs + (ll)K * u[a] % MOD * (b + 1) % MOD * f_[b + 1]) % MOD;
                }
                ll num = (rhs - lhs) % MOD;
                if (num < 0) num += MOD;
                // 1/((d-K)f1) = 1/(d-K) * 1/f1
                int dk = d - K;
                int iv = (dk > 0) ? invnum[dk] : (MOD - invnum[-dk]);
                u[d] = (int)(num % MOD * (ll)iv % MOD * (ll)invf1 % MOD);
            }
            for (i = 0; i <= n; i++) h_[i] = mulmod(u[i], invfact[K]);
        } else {
            // f[1]==0：移位后用 exp(K ln phi)
            static int phi[MAXN + 2], lnp[MAXN + 2], psi[MAXN + 2], w[MAXN + 2];
            int deg = n - p;
            // phi = f / z^p，常数项 f[p] != 0；先归一化成常数项 1 再取 ln
            int c0 = f_[p];
            int invc0 = powmod(c0, MOD - 2);
            for (i = 0; i <= deg; i++) phi[i] = mulmod(f_[p + i], invc0);
            polyLn(phi, lnp, deg);
            for (i = 0; i <= deg; i++) psi[i] = mulmod(lnp[i], K % MOD);
            // h = z^{pK} * f[p]^K * exp(K ln phi)，截到 z^n
            int need = n - p * K;
            if (need > deg) need = deg;
            if (need < 0) need = 0;
            polyExp(psi, w, need);
            int scale = powmod(c0, K);
            for (i = 0; i <= n; i++) h_[i] = 0;
            for (i = 0; i <= need; i++) h_[p * K + i] = mulmod(mulmod(w[i], scale), invfact[K]);
        }
    }

    // ---- 递推 g：g' = f'g - f'h ----
    g_[0] = 1;
    for (d = 1; d <= n; d++) {
        ll s = 0;
        for (int b = 0; b <= d - 1; b++) {
            int a = d - 1 - b;
            if (f_[b + 1] == 0) continue;
            int diff = submod(g_[a], h_[a]);
            if (!diff) continue;
            s += (ll)(b + 1) * f_[b + 1] % MOD * diff % MOD;
        }
        g_[d] = (int)(s % MOD * (ll)invnum[d] % MOD);
    }
    return g_[n];
}

int main() {
    if (scanf("%d %d %d", &n, &m, &K) != 3) return 0;
    N = 1 << n;
    size_t sz = (size_t)(n + 1) * N;
    Z = (int*)calloc(sz, sizeof(int));
    if (!Z) return 0;

    // 预处理逆元/阶乘逆元
    invnum[1] = 1;
    for (int i = 2; i <= 32; i++) invnum[i] = (int)((ll)(MOD - MOD / i) * invnum[MOD % i] % MOD);
    invfact[0] = 1;
    for (int i = 1; i <= 32; i++) invfact[i] = mulmod(invfact[i - 1], invnum[i]);

    for (int i = 0; i < m; i++) {
        int s;
        if (scanf("%d", &s) != 1) break;
        int pc = __builtin_popcount((unsigned)s);
        int* cell = &Z[(size_t)pc * N + s];
        int v = *cell + 1;
        if (v >= MOD) v -= MOD;
        *cell = v;
    }

    // 按层做子集 zeta 变换
    for (int r = 0; r <= n; r++) {
        int* A = Z + (size_t)r * N;
        for (int b = 0; b < n; b++) {
            int bit = 1 << b;
            for (int mask = 0; mask < N; mask++)
                if (mask & bit) { int t = A[mask] + A[mask ^ bit]; if (t >= MOD) t -= MOD; A[mask] = t; }
        }
    }

    static int pc2[1 << MAXN];
    for (int mask = 1; mask < N; mask++) pc2[mask] = pc2[mask >> 1] + (mask & 1);

    long long ans = 0;
    for (int mask = 0; mask < N; mask++) {
        for (int d = 0; d <= n; d++) f_[d] = Z[(size_t)d * N + mask];
        int val = solveComponent();
        if (val == 0) continue;
        int sgn = (n - pc2[mask]) & 1;
        if (sgn) ans -= val; else ans += val;
        if (ans >= (ll)MOD * MOD || ans <= -(ll)MOD * MOD) ans %= MOD;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    free(Z);
    return 0;
}
