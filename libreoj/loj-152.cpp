// LOJ-152 子集卷积
// n <= 20，求 h[S] = sum_{T subset S} f[T] * g[S\T]，模 1e9+9。
// 做法：按 popcount 分层 + 快速子集 zeta 变换（ranked zeta transform），
//       逐层点乘后莫比乌斯反演，取 rank == |S| 的那一层即为答案。
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

static const int MOD = 1000000009;
static int n, N;                 // N = 2^n

static int* F;                   // (n+1) * N，按 rank 分层存 zeta 变换结果
static int* G;
static int* H;

static inline int addmod(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
static inline int submod(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mulmod(int a, int b) { return (int)((long long)a * b % MOD); }

int main() {
    if (scanf("%d", &n) != 1) return 0;
    N = 1 << n;
    size_t sz = (size_t)(n + 1) * N;
    F = (int*)malloc(sz * sizeof(int));
    G = (int*)malloc(sz * sizeof(int));
    H = (int*)malloc(sz * sizeof(int));
    if (!F || !G || !H) return 0;
    memset(F, 0, sz * sizeof(int));
    memset(G, 0, sz * sizeof(int));
    memset(H, 0, sz * sizeof(int));

    // popcount
    static int pc[1 << 20];
    pc[0] = 0;
    for (int i = 1; i < N; i++) pc[i] = pc[i >> 1] + (i & 1);

    for (int mask = 0; mask < N; mask++) {
        int v; if (scanf("%d", &v) != 1) v = 0;
        if (v >= MOD) v %= MOD;
        F[(size_t)pc[mask] * N + mask] = v;
    }
    for (int mask = 0; mask < N; mask++) {
        int v; if (scanf("%d", &v) != 1) v = 0;
        if (v >= MOD) v %= MOD;
        G[(size_t)pc[mask] * N + mask] = v;
    }

    // 对每个 rank 做子集 zeta 变换
    for (int r = 0; r <= n; r++) {
        int* A = F + (size_t)r * N;
        for (int b = 0; b < n; b++) {
            int bit = 1 << b;
            for (int m = 0; m < N; m++)
                if (m & bit) A[m] = addmod(A[m], A[m ^ bit]);
        }
    }
    for (int r = 0; r <= n; r++) {
        int* A = G + (size_t)r * N;
        for (int b = 0; b < n; b++) {
            int bit = 1 << b;
            for (int m = 0; m < N; m++)
                if (m & bit) A[m] = addmod(A[m], A[m ^ bit]);
        }
    }

    // 逐点按 rank 卷积
    for (int k = 0; k <= n; k++) {
        int* C = H + (size_t)k * N;
        for (int i = 0; i <= k; i++) {
            const int* A = F + (size_t)i * N;
            const int* B = G + (size_t)(k - i) * N;
            for (int m = 0; m < N; m++) {
                int t = mulmod(A[m], B[m]);
                if (t) { int s = C[m] + t; if (s >= MOD) s -= MOD; C[m] = s; }
            }
        }
    }

    // 莫比乌斯反演
    for (int k = 0; k <= n; k++) {
        int* C = H + (size_t)k * N;
        for (int b = 0; b < n; b++) {
            int bit = 1 << b;
            for (int m = 0; m < N; m++)
                if (m & bit) C[m] = submod(C[m], C[m ^ bit]);
        }
    }

    // f 和 g 已用完，释放
    free(F); F = nullptr;
    free(G); G = nullptr;

    for (int mask = 0; mask < N; mask++) {
        int v = H[(size_t)pc[mask] * N + mask];
        printf("%d%c", v, mask + 1 == N ? '\n' : ' ');
    }
    return 0;
}
