// UOJ #699 【候选队互测2022】伟大 NIT 的贸易计划
// 模型：一个计划 <-> 一条状态序列 v_1(=初载)..v_n，满足 1 <= v_{i+1} <= min(m, v_i+K)，
//       且 v_1 <= min(m, v_n+K)（回到 1 号城市后再贸易一次）。
// 故 答案 = tr(A^n)，A[x][y] = [1 <= y <= min(m, x+K)]（状态 1..m）。
// 本文件为朴素版/部分分版（见 uoj-699.md 的能力边界）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll n, m, K;

static ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

// ---------- 一、m 较小：矩阵快速幂 O(m^3 log n) ----------
static ll solve_mat(int M) {
    // A[x][y] = [y <= min(m, x+K)]，0-indexed 状态
    vector<vector<ll>> A(M, vector<ll>(M, 0));
    for (int x = 0; x < M; x++) {
        ll up = min<ll>(M - 1, (ll)x + K);
        for (int y = 0; y <= (int)up; y++) A[x][y] = 1;
    }
    vector<vector<ll>> R(M, vector<ll>(M, 0));
    for (int i = 0; i < M; i++) R[i][i] = 1;
    vector<vector<ll>> T(M, vector<ll>(M, 0));
    ll e = n;
    while (e > 0) {
        if (e & 1) {
            for (int i = 0; i < M; i++)
                for (int k = 0; k < M; k++) {
                    ll v = R[i][k];
                    if (!v) continue;
                    const ll *ar = &A[k][0];
                    ll *rr = &T[i][0];
                    for (int j = 0; j < M; j++) rr[j] = (rr[j] + v * ar[j]) % MOD;
                }
            R.swap(T);
            for (int i = 0; i < M; i++) fill(T[i].begin(), T[i].end(), 0);
        }
        e >>= 1;
        if (e == 0) break;
        for (int i = 0; i < M; i++)
            for (int k = 0; k < M; k++) {
                ll v = A[i][k];
                if (!v) continue;
                const ll *ar = &A[k][0];
                ll *rr = &T[i][0];
                for (int j = 0; j < M; j++) rr[j] = (rr[j] + v * ar[j]) % MOD;
            }
        A.swap(T);
        for (int i = 0; i < M; i++) fill(T[i].begin(), T[i].end(), 0);
    }
    ll ans = 0;
    for (int i = 0; i < M; i++) ans = (ans + R[i][i]) % MOD;
    return ans;
}

// ---------- 二、中等规模：迭代 n 次，每步 O(m^2) 前缀和 ----------
// tr(A^n)：维护完整矩阵 X = A^t，每步 X = A*X（按列做前缀和）O(m^2)
// 覆盖子任务 2（n,m <= 1000, K <= 10）：实测 n=m=1000 约 3.4 s CPU。
static ll solve_dp(int M) {
    static const int P = 998244353;
    vector<int> X((size_t)M * M), Y((size_t)M * M), acc(M);
    for (int x = 0; x < M; x++) {
        int up = (int)min<ll>(M - 1, (ll)x + K);
        for (int y = 0; y <= up; y++) X[(size_t)x * M + y] = 1;
    }
    for (ll step = 1; step < n; step++) {
        // Y[x][y] = sum_{z <= x+K} X[z][y]
        for (int y = 0; y < M; y++) {
            int s = 0;
            for (int x = 0; x < M; x++) {
                s += X[(size_t)x * M + y]; if (s >= P) s -= P;
                acc[x] = s;
            }
            for (int x = 0; x < M; x++) {
                int up = (int)min<ll>(M - 1, (ll)x + K);
                Y[(size_t)x * M + y] = acc[up];
            }
        }
        X.swap(Y);
    }
    ll ans = 0;
    for (int i = 0; i < M; i++) { ans += X[(size_t)i * M + i]; if (ans >= P) ans -= P; }
    return ans;
}

int main() {
    if (scanf("%lld %lld %lld", &n, &m, &K) != 3) { fprintf(stderr, "bad input\n"); return 1; }
    if (m < 1 || n < 1 || K < 0) { fprintf(stderr, "bad range\n"); abort(); }

    // m == 1：只有一个状态，恒 1 条计划
    if (m == 1) { printf("1\n"); return 0; }
    // K == 0：x -> y 只允许 y <= x，闭合游走必须恒等 -> 每条初始量一个计划
    if (K == 0) { printf("%lld\n", m % MOD); return 0; }
    // n == 1：tr(A) = m
    if (n == 1) { printf("%lld\n", m % MOD); return 0; }
    // K >= m：A 为全 1 矩阵，tr(A^n) = m^n
    if (K >= m) { printf("%lld\n", pw(m % MOD, n)); return 0; }

    if (m <= 150) { printf("%lld\n", solve_mat((int)m)); return 0; }
    if ((double)n * (double)m * (double)m <= 1.2e9) { printf("%lld\n", solve_dp((int)m)); return 0; }

    // 超出本文件能力：如实报告（不应出现在测试中）
    fprintf(stderr, "OUT-OF-RANGE n=%lld m=%lld K=%lld\n", n, m, K);
    printf("0\n");
    return 0;
}
