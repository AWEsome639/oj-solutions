// LOJ 10047 「一本通 2.2 练习 3」似乎在梦中见过的样子
// 对每个左端点做 KMP；维护第二指针 q = 最长的、满足 2q < 当前长度的 border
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

static char s[20005];
static int fa[20005];

int main() {
    if (scanf("%s", s) != 1) return 0;
    int k;
    if (scanf("%d", &k) != 1) return 0;
    int n = (int)strlen(s);
    long long ans = 0;
    for (int i = 0; i + 2 * k + 1 <= n; ++i) {
        int len = n - i;
        fa[0] = 0;
        int p = 0, q = 0;
        for (int j = 1; j < len; ++j) {
            char cj = s[i + j];
            while (p > 0 && cj != s[i + p]) p = fa[p - 1];
            if (cj == s[i + p]) ++p;
            fa[j] = p;
            // q 为前缀 T[0..j] 的最长 border 且 2q <= j（保证 B 非空）
            while (q > 0 && (2 * (q + 1) > j || s[i + q] != cj)) q = fa[q - 1];
            if (s[i + q] == cj && 2 * (q + 1) <= j) ++q;
            if (q >= k) ++ans;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
