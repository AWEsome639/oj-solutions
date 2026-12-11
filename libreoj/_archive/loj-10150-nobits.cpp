// LOJ 10150 「一本通 5.1 练习 1」括号配对
// 区间 DP：dp[i][j] = 使 s[i..j] 成为 GBE 的最少添加字符数
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

int dp[105][105];
char s[105];

int main() {
    string str;
    if (!getline(cin, str)) return 0;
    while (!str.empty() && (str.back() == '\r' || str.back() == '\n')) str.pop_back();
    int n = (int)str.size();
    if (n == 0) { printf("0\n"); return 0; }
    for (int i = 0; i < n; ++i) {
        s[i] = str[i];
        dp[i][i] = 1;
    }
    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; ++k)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
            if ((s[i] == '(' && s[j] == ')') || (s[i] == '[' && s[j] == ']')) {
                int inner = (i + 1 <= j - 1) ? dp[i + 1][j - 1] : 0;
                dp[i][j] = min(dp[i][j], inner);
            }
        }
    }
    printf("%d\n", dp[0][n - 1]);
    return 0;
}
