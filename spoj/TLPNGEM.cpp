#include <cstdio>
#include <cstdlib>
#include <cstring>

static char s[20005];
static int tp[20005];
static int gemPrefix[20005];
static long long dp[20005];

int main() {
  int T;
  if (scanf("%d", &T) != 1) return 0;
  while (T--) {
    if (scanf("%s", s) != 1) return 0;
    int n = (int)strlen(s);
    int m = 0;
    int lastGem = -1;
    gemPrefix[0] = 0;
    for (int i = 0; i < n; ++i) {
      if (s[i] == '@') tp[m++] = i;
      if (s[i] == '*') lastGem = i;
      gemPrefix[i + 1] = gemPrefix[i] + (s[i] == '*' ? 1 : 0);
    }
    const long long INF = (long long)1 << 60;
    for (int i = 0; i < n; ++i) dp[i] = INF;
    dp[0] = 0;
    int j = 0;
    for (int i = 0; i < n; ++i) {
      if (dp[i] >= INF) continue;
      if (i + 1 < n && dp[i] + 1 < dp[i + 1]) dp[i + 1] = dp[i] + 1;
      if (s[i] == '@') {
        while (j < m && tp[j] < i) ++j;
        int start = j;
        while (start < m && tp[start] != i) ++start;
        if (start < m) {
          for (int k = start + 1; k <= start + 3 && k < m; ++k) {
            int to = tp[k];
            if (gemPrefix[to] - gemPrefix[i + 1] > 0) continue;
            if (dp[i] + 3 < dp[to]) dp[to] = dp[i] + 3;
          }
        }
      }
    }
    printf("%lld\n", dp[lastGem]);
  }
  return 0;
}
