// LOJ 10020 「一本通 1.3 例 3」小木棍（原题 CERC 1995 / POJ 1011 Sticks）
//
// 题意：N (N<=60) 段小木棍，每段长度 <= 50，由若干根等长的原木棍砍成，
//       求原木棍的最小可能长度；输出一行一个整数。
//
// 做法：设总长 total、最长段 maxlen。答案 L 必满足 L >= maxlen 且 L | total，
//       于是从小到大枚举 total 的约数 L，用 DFS 判断能否正好拼出 total / L 根长度 L。
//       第一个可行解即最小解。
//
// 剪枝（六条，缺一即 TLE）：
//   1) 段长降序排序，每根里先试长的（让剩余空间尽快变小，早失败早回溯）；
//   2) 只枚举 total 的约数，且 L >= maxlen（L < maxlen 时最长段无处安放）；
//   3) 同一搜索层里相同长度的段：前一根没用上，当前这根也不必再试
//      （两根等长的段在当前状态下完全可互换）；
//   4) 当前这根是新木棍的第一根（cur == 0）：此时必定放最长的未用段（各根可互换，
//      把它固定在这一根上不失解），于是"最长段都开不出头"就说明该 L 直接无解；
//   5) 当前这根恰好把正在拼的木棍填满，却仍然失败：该 L 无解（这一步的段长已无法避免）；
//   6) used[] 标记 + 回溯。
//
// 复杂度：约数个数很少（total <= 3000），搜索被上述剪枝压到极小，
//         最坏规模的实测结果见交付说明。
#include <cstdio>
#include <algorithm>
#include <functional>

namespace {

const int MAXN = 64;      // N <= 60，留一点余量

int n;                    // 段数
int a[MAXN];              // 各段长度，降序
int total;                // 总长
int target;               // 当前枚举的原木棍长度 L
int groups;               // 需要的原木棍根数 = total / L
bool used[MAXN];          // 剪枝 6：是否已用

// 已拼好 done 根；正在拼的这根已填 cur；本根内只能从下标 start 往后取（消除根内排列重复）。
bool dfs(int start, int cur, int done) {
    if (done == groups) return true;              // 全部拼完
    if (cur == target) return dfs(0, 0, done + 1); // 这一根满了，开下一根

    if (cur == 0) {
        // 剪枝 4：新的一根 —— 各根地位相同，直接放当前最长的未用段。
        int i = 0;
        while (i < n && used[i]) ++i;
        if (i == n) return false;                 // 没有可用的段了（不应发生）
        used[i] = true;
        bool ok = dfs(i + 1, a[i], done);         // 剪枝 6：回溯
        used[i] = false;
        return ok;                                // 最长段都开不了头 ⇒ 该 L 无解
    }

    for (int i = start; i < n; ++i) {
        if (used[i]) continue;
        // 剪枝 3：同层等长去重。
        if (i > start && !used[i - 1] && a[i] == a[i - 1]) continue;
        // 放不下就跳过；段长降序 ⇒ 后面只会更短，所以不能 break（只有升序才能 break）。
        if (cur + a[i] > target) continue;

        used[i] = true;                           // 剪枝 6：标记
        if (dfs(i + 1, cur + a[i], done)) {
            used[i] = false;
            return true;
        }
        used[i] = false;                          // 剪枝 6：回溯

        // 剪枝 5：刚好填满这一根却仍然失败 ⇒ 该 L 无解。
        if (cur + a[i] == target) return false;
    }
    return false;
}

}  // namespace

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n < 1 || n > MAXN) return 0;              // 题目保证 1 <= n <= 60，这里做个下界保护

    total = 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 0;
        total += a[i];
    }

    std::sort(a, a + n, std::greater<int>());     // 剪枝 1：降序

    // 剪枝 2：L 只取 total 的约数，且 L >= a[0]（最长段）。
    for (int L = a[0]; L <= total; ++L) {
        if (total % L != 0) continue;
        target = L;
        groups = total / L;
        std::fill(used, used + n, false);
        if (dfs(0, 0, 0)) {
            printf("%d\n", L);
            return 0;
        }
    }

    printf("%d\n", total);                        // 兜底：整根即总长
    return 0;
}
