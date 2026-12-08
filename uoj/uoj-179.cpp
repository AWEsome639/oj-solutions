// UOJ #179 线性规划
// 标准型: max c^T x  s.t.  A x <= b, x >= 0
// 做法: 单纯形（两阶段法 Phase I/II）
//   Phase I : 处理 b_i < 0（松弛基不可行），引入人工变量求可行解；最优值仍为负 => Infeasible
//   Phase II: 可行基上求最优；若有负约化费用但无正元素可出基 => Unbounded
//   进基取约化费用最负者, 平局取变量编号最小者(Bland 平局判据)
// 规模: n, m <= 20, |a|,|b|,|c| <= 100, 精度要求 1e-6
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

static const long double EPS = 1e-12;   // 改 A: 只提高精度类型与阈值

static int m_, n_;
static vector<int> B, N;          // 基变量 / 非基变量
static vector<vector<long double> > D; // 单纯形表

// 以 (r,s) 为主元旋转
static void pivot(int r, int s) {
    long double inv = 1.0L / D[r][s];
    for (int i = 0; i < m_ + 2; ++i)
        if (i != r && fabsl(D[i][s]) > 0)
            for (int j = 0; j < n_ + 2; ++j)
                if (j != s) D[i][j] -= D[r][j] * D[i][s] * inv;
    for (int j = 0; j < n_ + 2; ++j) if (j != s) D[r][j] *= inv;
    for (int i = 0; i < m_ + 2; ++i) if (i != r) D[i][s] *= -inv;
    D[r][s] = inv;
    swap(B[r], N[s]);
}

// phase = 1: 最小化人工变量; phase = 2: 原始目标
static bool simplex(int phase) {
    int x = (phase == 1) ? m_ + 1 : m_;
    for (;;) {
        // 进基: 约化费用最负者; 平局取变量编号最小者
        int s = -1;
        for (int j = 0; j <= n_; ++j) {
            if (phase == 2 && N[j] == -1) continue;
            if (s == -1 || D[x][j] < D[x][s] - EPS ||
                (fabsl(D[x][j] - D[x][s]) <= EPS && N[j] < N[s])) s = j;
        }
        if (D[x][s] > -EPS) return true;          // 已最优
        int r = -1;
        long double bestRatio = 0;
        for (int i = 0; i < m_; ++i) {
            if (D[i][s] < EPS) continue;
            long double ratio = D[i][n_ + 1] / D[i][s];
            if (r == -1 || ratio < bestRatio - EPS ||
                (fabsl(ratio - bestRatio) <= EPS && B[i] < B[r])) { r = i; bestRatio = ratio; }
        }
        if (r == -1) return false;                // 无出基行 => 无界
        pivot(r, s);
    }
}

// 返回 1=最优(值写入 val, 解写入 x), 0=不可行, -1=无界
static int solveLP(const vector<vector<long double> > &A, const vector<long double> &b,
                   const vector<long double> &c, long double &val, vector<long double> &x) {
    m_ = (int)b.size();
    n_ = (int)c.size();
    N.assign((size_t)n_ + 1, 0);
    B.assign((size_t)m_, 0);
    D.assign((size_t)m_ + 2, vector<long double>((size_t)n_ + 2, 0.0L));
    for (int i = 0; i < m_; ++i)
        for (int j = 0; j < n_; ++j) D[i][j] = A[i][j];
    for (int i = 0; i < m_; ++i) { B[i] = n_ + i; D[i][n_] = -1; D[i][n_ + 1] = b[i]; }
    for (int j = 0; j < n_; ++j) { N[j] = j; D[m_][j] = -c[j]; }
    N[n_] = -1;
    D[m_ + 1][n_] = 1;

    // 选 b 最小的行；若为负则需要 Phase I
    int r = 0;
    for (int i = 1; i < m_; ++i) if (D[i][n_ + 1] < D[r][n_ + 1]) r = i;
    if (D[r][n_ + 1] < -EPS) {
        pivot(r, n_);                      // 引入人工变量
        if (!simplex(1) || D[m_ + 1][n_ + 1] < -EPS) return 0;   // 不可行
        for (int i = 0; i < m_; ++i)
            if (B[i] == -1) {              // 人工变量还在基里, 用非人工列替换
                int s = -1;
                for (int j = 0; j <= n_; ++j) {
                    if (s == -1 || D[i][j] < D[i][s] - EPS ||
                        (fabsl(D[i][j] - D[i][s]) <= EPS && N[j] < N[s])) s = j;
                }
                pivot(i, s);
            }
    }
    if (!simplex(2)) return -1;            // 无界
    x.assign((size_t)n_, 0.0L);
    for (int i = 0; i < m_; ++i) if (B[i] < n_) x[B[i]] = D[i][n_ + 1];
    val = D[m_][n_ + 1];
    return 1;
}

int main() {
    int n = 0, m = 0, t = 0;
    if (scanf("%d %d %d", &n, &m, &t) != 3) return 0;
    vector<long double> c((size_t)n);
    for (int j = 0; j < n; ++j) { int v = 0; if (scanf("%d", &v) != 1) v = 0; c[j] = v; }
    vector<vector<long double> > A((size_t)m, vector<long double>((size_t)n, 0.0L));
    vector<long double> b((size_t)m, 0.0L);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) { int v = 0; if (scanf("%d", &v) != 1) v = 0; A[i][j] = v; }
        int v = 0;
        if (scanf("%d", &v) != 1) v = 0;
        b[i] = v;
    }

    long double val = 0;
    vector<long double> x;
    int st = solveLP(A, b, c, val, x);
    if (st == 0) { printf("Infeasible\n"); return 0; }
    if (st == -1) { printf("Unbounded\n"); return 0; }

    // 改 C: 先把解里的数值噪声夹干净, 再用最终 x 重新累加目标值
    // 这样 checker 的第一项检验 (F - sum c_j x_j == 0) 与输出严格自洽
    for (int j = 0; j < n; ++j) {
        long double v = x[j];
        if (v < 0 && v > -1e-6L) v = 0;       // 夹掉数值噪声
        x[j] = v;
    }
    {
        long double recomputed = 0.0L;
        for (int j = 0; j < n; ++j) recomputed += c[j] * x[j];
        val = recomputed;
    }
    if (fabsl(val) < 1e-9L) val = 0;   // 避免 -0.000000
    printf("%.10Lf\n", val);
    if (t == 1) {
        for (int j = 0; j < n; ++j) {
            if (j) printf(" ");
            printf("%.10Lf", x[j]);
        }
        printf("\n");
    }
    return 0;
}
