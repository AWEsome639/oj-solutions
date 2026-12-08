// P1481 魔族密码：最长词链，前一个词必须是后一个词的前缀
// 单词已按字典序给出 ⇒ 前缀一定出现在前面 ⇒ O(N^2 * L) 足够（N≤2000, L≤75）
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
static char w[2005][80];
static int len[2005], dp[2005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) { scanf("%s", w[i]); len[i] = (int)strlen(w[i]); }
    int best = 0;
    for (int i = 0; i < n; ++i) {
        dp[i] = 1;
        for (int j = 0; j < i; ++j)
            if (len[j] < len[i] && strncmp(w[j], w[i], len[j]) == 0)
                dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    printf("%d\n", best);
    return 0;
}
