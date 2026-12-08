// LOJ 2342 「JOI 2016 Final」橙子装箱 —— AC 解法
// 题面：work/easy/loj2342_statement.md ｜ 提交：https://loj.ac/p/2342
//
// ============================ 题意 ============================
// 把 1..N 切成若干连续段（每段内橙子编号连续），每段长度 <= M。
// 一段的成本 = K + len * (段内 max A - 段内 min A)。
// 求总成本最小值。答案可能爆 int（样例 4 已给出 1e10）。
//
// ======================= 推导与正确性证明 =======================
// 任何装箱方案把 1..N 划分成若干连续段，段长 <= M；成本是各段成本之和。
// 定义 dp[i] = 只装前 i 个橙子的最小成本，dp[0] = 0。
// 设最优方案中最后一个箱子装的是 (j, i]（j<i，段长 i-j <= M），
// 则去掉这一段后，前 j 个的装法是合法方案，其成本 >= dp[j]；反过来，
// 任意前 j 个的合法方案接上这一段仍是合法方案。于是
//     dp[i] = min_{max(0,i-M) <= j <= i-1} { dp[j] + K + (i-j)*(max_{j<k<=i}A_k - min_{j<k<=i}A_k) }。
// 由归纳法：右侧每个候选都是合法方案的成本，故 dp[i] >= 最优；而取最优方案
// 的最后一段对应的 j 时右侧恰好等于该方案成本，故 dp[i] <= 最优。等号成立。
// 答案 = dp[N]。
//
// 枚举 j 时从 i-1 递减到 max(0,i-M)，窗口 [j+1, i] 每次只并入一个 A[j+1]，
// 用两个变量 mn/mx 维护区间最值，单次转移 O(1)。
// 总复杂度 O(N*M) 时间、O(N) 空间；N=2e4、M=1e3 时约 2e7 次转移。
//
// ========================= 逐子任务覆盖表 =========================
// | Subtask | 限制                    | 本解工作量        | 结论 |
// |---------|-------------------------|-------------------|------|
// | 1 (20)  | N<=20,  M<=1000         | N*M <= 2e4        | 通过 |
// | 2 (50)  | N<=2000,M<=100          | N*M <= 2e5        | 通过 |
// | 3 (30)  | N<=2e4, M<=1000         | N*M <= 2e7        | 通过 |
// 空间 O(N) <= 2e4 个 long long，远小于 256 MiB。
//
// ============================ 坑 ============================
// 1) 答案爆 int：单箱成本可达 1e9 + 1000*(1e9-1) ≈ 1.0e12，
//    总成本可达 2e4 * 1e12 = 2e16，必须 long long 全程计算。
// 2) 没有使用移位，不存在 int >> b (b>=32) 的 UB；也不做任何 clamp，
//    mn/mx 用 LLONG_MAX / 0 初值后必被 A[j+1] (>=1) 覆盖。
// 3) 全同数组的闭合验证：所有 A 相同 => 每箱 max-min=0，
//    答案 = K * ceil(N/M)（箱子越少越好），用于端点自检。
//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll INF = (ll)4e18;  // > 可行答案上界 2e16，留足余量

// A 为 1-indexed，A[1..N]
static ll solve(int N, int M, ll K, const vector<ll>& A) {
    vector<ll> dp(N + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        ll mn = LLONG_MAX, mx = 0;          // A[k] >= 1，mx 初值 0 必被覆盖
        const int lo = max(0, i - M);       // 最后一段起点 j 的下界
        for (int j = i - 1; j >= lo; --j) {
            // 窗口 [j+1, i]；j 递减时新并入一个 A[j+1]
            mn = min(mn, A[j + 1]);
            mx = max(mx, A[j + 1]);
            ll len = (ll)(i - j);
            ll cand = dp[j] + K + len * (mx - mn);
            if (cand < dp[i]) dp[i] = cand;
        }
    }
    return dp[N];
}

int main() {
    int N, M;
    ll K;
    if (scanf("%d %d %lld", &N, &M, &K) != 3) return 0;
    vector<ll> A(N + 1);
    for (int i = 1; i <= N; ++i) {
        if (scanf("%lld", &A[i]) != 1) return 0;
    }
    printf("%lld\n", solve(N, M, K, A));
    return 0;
}
