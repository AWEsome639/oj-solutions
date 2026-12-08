// LOJ-2348 「JOI 2018 Final」美术展览
// 题意：N 件物品，每件有尺寸 A_i 与价值 B_i（B_i >= 1）。选一个非空子集 S，
//       最大化  sum_{i in S} B_i - (max_{i in S} A_i - min_{i in S} A_i)。
// 数据：2 <= N <= 5e5，1 <= A_i <= 1e15，1 <= B_i <= 1e9。
//
// ============================ 推导与证明 ============================
// 1) 把物品按 A 升序排序（相等时任意）。设排序后数组下标 0..N-1。
//    结论：存在一个最优解恰好是排序后的一个连续区间 [l, r]。
//    证明：取任一最优子集 S，令 l = min{下标}, r = max{下标}。对任意 l <= k <= r，
//    排序保证 A_l <= A_k <= A_r，故把 k 加进 S 后 max A 与 min A 都不变（极差不变），
//    而 B_k >= 1 > 0，目标值严格变大——若 k 不在 S 中则与最优性矛盾。
//    因此 S 必包含 [l, r] 的全部物品，且不会包含区间外的物品（那会改变 l/r），
//    即 S 就是一个连续区间。证毕。
//    （若最优区间边界切开了相同 A 的一段：把同 A 的其余物品补进来，极差不变、
//      价值和增加，仍不劣；所以“按 (A,B) 排序后取连续段”不会漏掉最优值。）
//
// 2) 记 P[i] = B_0 + ... + B_{i-1}（P[0] = 0）。区间 [l, r] 的值为
//        P[r+1] - P[l] - (A_r - A_l)
//      = (P[r+1] - A_r) + (A_l - P[l]).
//    对固定 r，只需让第二项最大：bestL(r) = max_{0 <= l <= r} (A_l - P[l])。
//
// 3) 一趟扫描：r 从 0 到 N-1，先更新 bestL（把 l = r 纳入），再算
//        ans = max(ans, P[r+1] - A_r + bestL).
//    这覆盖了所有 0 <= l <= r < N，由 (1)(2) 即为所求。允许 l = r（只选一件）。
//
// 4) 取值范围：P[N] <= 5e5 * 1e9 = 5e14，A <= 1e15，故
//    |P[r+1] - A_r + bestL| <= 1e15 + 5e14 + 1e15 = 2.5e15 < 9.22e18 = LLONG_MAX，
//    全部用 long long 不会溢出。官方样例 3 的答案 4232545716 > 2^32，用 int 必错。
//    答案是单件价值 sum 减去非负极差，且 B_i >= 1，故答案 >= 1，无需 clamp。
//
// 复杂度：排序 O(N log N)，扫描 O(N)，空间 O(N)（前缀和数组）。
// 逐子任务覆盖：N<=16 / N<=300 / N<=5000 / N<=5e5 全部由同一 O(N log N) 覆盖；
//   N<=16 另有 2^N 枚举暴力逐一对拍（见 loj2348_verify.md）。
// =====================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<pair<ll, ll> > a(n);  // (A_i, B_i)
    for (int i = 0; i < n; ++i) {
        long long A, B;
        scanf("%lld %lld", &A, &B);
        a[i] = make_pair(A, B);
    }
    sort(a.begin(), a.end());  // 先按 A 升序；A 相等时按 B 升序，任意均可

    vector<ll> P(n + 1, 0);
    for (int i = 0; i < n; ++i) P[i + 1] = P[i] + a[i].second;

    const ll NEG = LLONG_MIN / 4;  // 远低于任何真实取值（>= -1e15），不参与答案
    ll bestL = NEG;                // max_{0<=l<=r} (A_l - P[l])
    ll ans = NEG;
    for (int r = 0; r < n; ++r) {
        // 把 l = r 纳入候选：A_r - P[r]
        ll cur = a[r].first - P[r];
        if (cur > bestL) bestL = cur;
        // 以 r 为右端点（l <= r 任取）的最优值
        ll cand = P[r + 1] - a[r].first + bestL;
        if (cand > ans) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
