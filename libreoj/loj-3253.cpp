// LOJ-3253 「JOI 2020 Final」JJOOII 2
// 操作 1/2 免费删首尾，操作 3 花代价删中间字符 ⇒ 最终保留的是原串某个连续段里的一个子序列，
// 代价 = 段长 - 3K。要构造 K 级 JOI-串就是选 K 个 J、紧接其后 K 个 O、再紧接其后 K 个 I。
// 枚举第一个 J 的位置 i：之后贪心取最早的 K 个 J（末位记 Jend），再从 Jend 之后取最早的
// K 个 O（末位 Oend），再从 Oend 之后取最早的 K 个 I（末位 Iend），
// 该方案的代价 = Iend - i + 1 - 3K；对所有 i 取最小，无解输出 -1。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, K;
    if (scanf("%d %d", &n, &K) != 2) return 0;
    static char s[200005];
    if (scanf("%s", s) != 1) return 0;

    vector<int> pos[3];  // 0=J 1=O 2=I 的出现位置
    pos[0].reserve(n); pos[1].reserve(n); pos[2].reserve(n);
    for (int i = 0; i < n; i++) {
        if (s[i] == 'J') pos[0].push_back(i);
        else if (s[i] == 'O') pos[1].push_back(i);
        else pos[2].push_back(i);
    }

    int ans = -1;
    for (int t = 0; t + K - 1 < (int)pos[0].size(); t++) {
        int istart = pos[0][t];
        int jend = pos[0][t + K - 1];
        // jend 之后最早的 K 个 O
        int o1 = (int)(upper_bound(pos[1].begin(), pos[1].end(), jend) - pos[1].begin());
        if (o1 + K - 1 >= (int)pos[1].size()) continue;
        int oend = pos[1][o1 + K - 1];
        // oend 之后最早的 K 个 I
        int i1 = (int)(upper_bound(pos[2].begin(), pos[2].end(), oend) - pos[2].begin());
        if (i1 + K - 1 >= (int)pos[2].size()) continue;
        int iend = pos[2][i1 + K - 1];
        int cost = iend - istart + 1 - 3 * K;
        if (ans < 0 || cost < ans) ans = cost;
    }
    printf("%d\n", ans);
    return 0;
}
