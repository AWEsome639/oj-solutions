// UOJ #519 【美团杯2020】查查查乐乐
// 题意：给定只含 'x'(查) / 'l'(乐) 的串 s（1<=|s|<=100，t<=1000）。
//       危险 <=> s 以 "xxxll" 为子序列（删若干字后可成为 xxxll）。
//       每次操作可把某一位 x<->l（代价 1），求最少操作数使 s 不再危险。
// 做法：把“是否已出现 xxxll 子序列”建成确定性自动机（左端贪心匹配），
//       状态 j = 已匹配上的模式前缀长度 j in [0,4]；j=5 即危险，直接禁止进入。
//       逐位决定最终字符 c（与原字符不同则代价 +1），dp 取最小代价。O(n*5*2)。
#include <cstdio>     // scanf, printf
#include <cstring>    // strlen, memcpy
#include <algorithm>  // std::min

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    char buf[256];
    const int INF = 1000000000;
    for (int tc = 0; tc < t; ++tc) {
        if (scanf("%255s", buf) != 1) break;
        const int n = (int)strlen(buf);
        // dp[j] = 处理完当前前缀、自动机处于状态 j 的最小代价
        int dp[6], nd[6];
        for (int j = 0; j < 6; ++j) dp[j] = INF;
        dp[0] = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 6; ++j) nd[j] = INF;
            for (int j = 0; j <= 4; ++j) {           // 状态 5 是危险态，不作为来源
                if (dp[j] >= INF) continue;
                for (int k = 0; k < 2; ++k) {
                    const char c = (k == 0) ? 'x' : 'l';
                    // 贪心匹配模式 "xxxll"：j<3 时需要 x，j>=3 时需要 l
                    int nj = j;
                    if (c == 'x') { if (nj < 3) ++nj; }
                    else          { if (nj >= 3 && nj < 5) ++nj; }
                    if (nj >= 5) continue;           // 已成 xxxll 子序列 => 该方案非法
                    const int cost = dp[j] + (c != buf[i] ? 1 : 0);
                    if (cost < nd[nj]) nd[nj] = cost;
                }
            }
            for (int j = 0; j < 6; ++j) dp[j] = nd[j];
        }
        int ans = INF;
        for (int j = 0; j <= 4; ++j) if (dp[j] < ans) ans = dp[j];
        printf("%d\n", ans);
    }
    return 0;
}
