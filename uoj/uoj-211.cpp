// UOJ #211 【UER #6】逃跑
// 题意：带权二维随机游走 n 步（上下左右权值 w1..w4，单步概率与权值成正比），
//       X = 经过的不同位置个数（含起点）。求 V*(sum w)^n mod 998244353，
//       其中题面把 V 定义为 sum_i (d_i - mean)^2（不除方案数），于是
//          V*all = all*sum d_i^2 - (sum d_i)^2,   all = W^n.
// 做法 O(n^4)：
//   s(m,x,y) = 走 m 步净位移 (x,y) 的带权方案数。
//   f[p] = 走 p 步且第 p 步落在"首次经过"的格子上的方案数：
//          f[0]=1,  f[p] = W^p - sum_{j<p} f[j]*s(p-j,0,0)
//   sum d = sum_{i=0..n} f[i]*W^(n-i)
//   g[p][d] (d != 0) = 走 p 步、第 p 步首次经过终点 B、且 B-d 在 p 步以前被经过的方案数。
//          g[p][d] = sum_{k<p} ( f[k]*s(p-k,d) - g[k][-d]*s(p-k,d) - g[k][d]*s(p-k,0,0) )
//   sum d^2 = sum d + 2*sum_{p=1..n} ( sum_{d!=0} g[p][d] ) * W^(n-p)
//   答案 = W^n * sum d^2 - (sum d)^2
#include <cstdio>
#include <cstddef>
#include <vector>

typedef long long ll;

static const int MOD = 998244353;

static inline int addmod(int a, int b) { int r = a + b; if (r >= MOD) r -= MOD; return r; }
static inline int submod(int a, int b) { int r = a - b; if (r < 0) r += MOD; return r; }
static inline int mulmod(int a, int b) { return (int)((ll)a * b % MOD); }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long w[4];
    for (int i = 0; i < 4; i++) if (scanf("%lld", &w[i]) != 1) return 0;

    // 0=上 1=下 2=左 3=右
    static const int DX[4] = {0, 0, -1, 1};
    static const int DY[4] = {1, -1, 0, 0};
    int wm[4];
    for (int i = 0; i < 4; i++) wm[i] = (int)(w[i] % MOD);

    long long Wl = w[0] + w[1] + w[2] + w[3];
    int W = (int)(Wl % MOD);
    if (n < 0) return 0;

    const int SZ = 2 * n + 1, OFF = n;
    const size_t CELLS = (size_t)SZ * SZ;
    const size_t IDX0 = (size_t)OFF * SZ + OFF;

    std::vector<int> allp(n + 1);
    allp[0] = 1;
    for (int i = 1; i <= n; i++) allp[i] = mulmod(allp[i - 1], W);

    // s[m][x][y]
    std::vector<std::vector<int> > s(n + 1);
    for (int m = 0; m <= n; m++) s[m].assign(CELLS, 0);
    s[0][IDX0] = 1;
    for (int m = 1; m <= n; m++) {
        const std::vector<int> &pr = s[m - 1];
        std::vector<int> &cu = s[m];
        int lim = m - 1;
        for (int x = -lim; x <= lim; x++) {
            int ax = x < 0 ? -x : x;
            int rem = lim - ax;
            for (int y = -rem; y <= rem; y++) {
                int v = pr[(size_t)(x + OFF) * SZ + (y + OFF)];
                if (!v) continue;
                for (int d = 0; d < 4; d++) {
                    if (!wm[d]) continue;
                    int nx = x + DX[d], ny = y + DY[d];
                    size_t id = (size_t)(nx + OFF) * SZ + (ny + OFF);
                    cu[id] = addmod(cu[id], mulmod(v, wm[d]));
                }
            }
        }
    }

    // f[p]
    std::vector<int> f(n + 1, 0);
    f[0] = 1;
    for (int p = 1; p <= n; p++) {
        int val = allp[p];
        for (int j = 0; j < p; j++) {
            int sm = s[p - j][IDX0];
            if (sm) val = submod(val, mulmod(f[j], sm));
        }
        f[p] = val;
    }

    // sum d
    int S1 = 0;
    for (int i = 0; i <= n; i++) S1 = addmod(S1, mulmod(f[i], allp[n - i]));

    // g[p][d]
    std::vector<std::vector<int> > g(n + 1);
    for (int p = 0; p <= n; p++) g[p].assign(CELLS, 0);

    std::vector<int> gsum(n + 1, 0);   // sum_{d!=0} g[p][d]

    for (int p = 1; p <= n; p++) {
        std::vector<int> &gp = g[p];
        // 第一类项：f[k]*s(m,d) - g[k][-d]*s(m,d)，只需 s(m,d)!=0 的 d
        for (int k = 0; k < p; k++) {
            int m = p - k;
            const std::vector<int> &sp = s[m];
            const std::vector<int> &gk = g[k];
            int fk = f[k];
            int lim = m;
            for (int x = -lim; x <= lim; x++) {
                int ax = x < 0 ? -x : x;
                int rem = lim - ax;
                // |x|+|y| 与 m 同奇偶 <=> y 与 rem 同奇偶，而 -rem 与 rem 同奇偶
                for (int y = -rem; y <= rem; y += 2) {
                    size_t idx = (size_t)(x + OFF) * SZ + (y + OFF);
                    int sd = sp[idx];
                    if (!sd) continue;
                    int c = submod(fk, gk[(size_t)(OFF - x) * SZ + (OFF - y)]);
                    gp[idx] = addmod(gp[idx], mulmod(c, sd));
                }
            }
        }
        // 第二类项：-g[k][d]*s(m,0)，d 全部（g[k][d] 在 |d|_1<=k 才非零）
        for (int k = 0; k < p; k++) {
            int m = p - k;
            int s0 = s[m][IDX0];
            if (!s0) continue;
            const std::vector<int> &gk = g[k];
            int lim = k;
            for (int x = -lim; x <= lim; x++) {
                int ax = x < 0 ? -x : x;
                int rem = lim - ax;
                for (int y = -rem; y <= rem; y++) {
                    size_t idx = (size_t)(x + OFF) * SZ + (y + OFF);
                    int v = gk[idx];
                    if (!v) continue;
                    gp[idx] = submod(gp[idx], mulmod(v, s0));
                }
            }
        }
        // 统计 sum_{d != 0} g[p][d]
        int acc = 0;
        int lim = p;   // 支撑集: |d|_1 <= p
        for (int x = -lim; x <= lim; x++) {
            int ax = x < 0 ? -x : x;
            int rem = lim - ax;
            for (int y = -rem; y <= rem; y++) {
                if (x == 0 && y == 0) continue;
                int v = gp[(size_t)(x + OFF) * SZ + (y + OFF)];
                if (v) acc = addmod(acc, v);
            }
        }
        gsum[p] = acc;
    }

    // sum d^2
    int S2 = S1;
    for (int p = 1; p <= n; p++) {
        S2 = addmod(S2, mulmod(addmod(gsum[p], gsum[p]), allp[n - p]));
    }

    int ans = submod(mulmod(allp[n], S2), mulmod(S1, S1));
    printf("%d\n", ans);
    return 0;
}
