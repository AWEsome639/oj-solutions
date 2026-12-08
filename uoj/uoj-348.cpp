// UOJ #348 【WC2018】州区划分
// 标准 IO（附件只有 ex_1/ex_2，无 grader.cpp / *.h），必须有 main。
// 做法：合法州判定 + 按“最后一段”展开的集合幂级数递推，逐层 SOS(子集 zeta) 卷积，O(2^n * n^2)
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <vector>

typedef long long ll;
typedef unsigned int u32;
typedef unsigned char u8;

static const int MOD = 998244353;

static inline int mulm(int a, int b) { return (int)((ll)a * b % MOD); }
static int modpow(int a, int e) { ll r = 1, x = a % MOD; while (e > 0) { if (e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; } return (int)r; }

int main() {
    int n, m, p;
    if (scanf("%d %d %d", &n, &m, &p) != 3) return 0;
    std::vector<u32> adj((size_t)n, 0u);
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) break;
        --u; --v;
        adj[(size_t)u] |= 1u << v;
        adj[(size_t)v] |= 1u << u;
    }
    std::vector<int> w((size_t)n, 0);
    for (int i = 0; i < n; i++) scanf("%d", &w[(size_t)i]);

    if (n == 0) { printf("1\n"); return 0; }

    const int N = 1 << n;
    std::vector<int> Wt((size_t)N, 0);   // 子集点权和
    std::vector<u8>  pcv((size_t)N, 0);  // popcount
    for (int S = 1; S < N; S++) {
        int v = __builtin_ctz((u32)S);
        int T = S & (S - 1);
        Wt[(size_t)S] = Wt[(size_t)T] + w[(size_t)v];
        pcv[(size_t)S] = (u8)(pcv[(size_t)T] + 1);
    }

    // 合法州：|S|>=2 且 非(内部诱导子图连通 且 所有点度数均为偶)
    // 单点州非法（长度 0 的回路可以“经过”它，故存在这样的路径 => 不合法）
    std::vector<u8> legal((size_t)N, 0);
    for (int S = 1; S < N; S++) {
        if (pcv[(size_t)S] < 2) { legal[(size_t)S] = 0; continue; }
        // 是否存在奇度点
        int t = S; bool odd = false;
        while (t) {
            int v = __builtin_ctz((u32)t); t &= t - 1;
            if (__builtin_popcount(adj[(size_t)v] & (u32)S) & 1) { odd = true; break; }
        }
        if (odd) { legal[(size_t)S] = 1; continue; }   // 有奇度点 => 无欧拉回路 => 合法
        // 全部偶度，检查连通性
        int v0 = __builtin_ctz((u32)S);
        u32 vis = 0u, frontier = 1u << v0;
        while (frontier) {
            vis |= frontier;
            u32 nf = 0u, f2 = frontier;
            while (f2) { int u = __builtin_ctz(f2); f2 &= f2 - 1; nf |= adj[(size_t)u]; }
            frontier = nf & (u32)S & ~vis;
        }
        legal[(size_t)S] = (vis == (u32)S) ? 0 : 1;    // 连通且全偶 => 非法
    }

    // pw[S] = Wt[S]^p mod ; invWp[S] = (Wt[S]^p)^{-1} mod（S>=1 时 Wt>=1）
    std::vector<int> pw((size_t)N, 0), invWp((size_t)N, 0);
    {
        std::vector<int> pre((size_t)N, 1);
        for (int S = 1; S < N; S++) pre[(size_t)S] = mulm(pre[(size_t)S - 1], Wt[(size_t)S]);
        int inv = modpow(pre[(size_t)N - 1], MOD - 2);
        std::vector<int> invW((size_t)N, 0);
        for (int S = N - 1; S >= 1; S--) {
            invW[(size_t)S] = mulm(inv, pre[(size_t)S - 1]);
            inv = mulm(inv, Wt[(size_t)S]);
        }
        for (int S = 1; S < N; S++) {
            if (p == 0) { pw[(size_t)S] = 1; invWp[(size_t)S] = 1; }
            else if (p == 1) { pw[(size_t)S] = Wt[(size_t)S] % MOD; invWp[(size_t)S] = invW[(size_t)S]; }
            else {
                int q = mulm(Wt[(size_t)S] % MOD, Wt[(size_t)S] % MOD);
                pw[(size_t)S] = q;
                invWp[(size_t)S] = mulm(invW[(size_t)S], invW[(size_t)S]);
            }
        }
    }

    // G[j][S] = sum_{T subset S, |T|=j} h[T],  h[T] = Wt[T]^p * [T 合法], h[0]=0
    const size_t NN = (size_t)(n + 1) * (size_t)N;
    std::vector<int> G(NN, 0), F(NN, 0);
    for (int S = 1; S < N; S++)
        if (legal[(size_t)S]) G[(size_t)pcv[(size_t)S] * N + S] = pw[(size_t)S];

    // 子集 zeta（SOS）
    for (int j = 2; j <= n; j++) {
        int *gj = &G[(size_t)j * N];
        for (int b = 0; b < n; b++) {
            int bit = 1 << b, st = bit << 1;
            for (int base = 0; base < N; base += st)
                for (int S = base + bit; S < base + st; S++) {
                    int t = gj[S] + gj[S ^ bit];
                    if (t >= MOD) t -= MOD;
                    gj[S] = t;
                }
        }
    }

    // F[0][S] = zeta(f_0) = 1 (f[empty]=1)
    {
        int *f0 = &F[0];
        for (int S = 0; S < N; S++) f0[S] = 1;
    }

    std::vector<int> C((size_t)N, 0);
    int ans = 0;
    const int FULL = N - 1;
    for (int k = 1; k <= n; k++) {
        // C[S] = zeta( sum_{i=0}^{k-1} f_i * h_{k-i} ) 的第 k 档
        for (int S = 0; S < N; S++) {
            int pcs = pcv[(size_t)S];
            if ((pcs << 1) < k) { C[(size_t)S] = 0; continue; }
            int lo = k - pcs; if (lo < 0) lo = 0;
            int hi = k - 1; if (hi > pcs) hi = pcs;
            ll acc = 0;
            for (int i = lo; i <= hi; i++) {
                int a = F[(size_t)i * N + S];
                int b = G[(size_t)(k - i) * N + S];
                if (a && b) acc += (ll)a * b % MOD;
            }
            C[(size_t)S] = (int)(acc % MOD);
        }
        // Mobius
        for (int b = 0; b < n; b++) {
            int bit = 1 << b, st = bit << 1;
            for (int base = 0; base < N; base += st)
                for (int S = base + bit; S < base + st; S++) {
                    int t = C[(size_t)S] - C[(size_t)(S ^ bit)];
                    if (t < 0) t += MOD;
                    C[(size_t)S] = t;
                }
        }
        // f[S] = C[S] / Wt[S]^p , |S|=k
        int *fk = &F[(size_t)k * N];
        for (int S = 0; S < N; S++)
            if (pcv[(size_t)S] == k) fk[S] = mulm(C[(size_t)S], invWp[(size_t)S]);
        if (k == n) { ans = fk[FULL]; break; }   // 只剩全集，无需再做 zeta
        // zeta(f_k)
        for (int b = 0; b < n; b++) {
            int bit = 1 << b, st = bit << 1;
            for (int base = 0; base < N; base += st)
                for (int S = base + bit; S < base + st; S++) {
                    int t = fk[S] + fk[S ^ bit];
                    if (t >= MOD) t -= MOD;
                    fk[S] = t;
                }
        }
    }

    printf("%d\n", ans % MOD);
    return 0;
}
