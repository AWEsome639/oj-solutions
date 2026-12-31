#include <bits/stdc++.h>
using namespace std;

int main() {
  int T;
  if (scanf("%d", &T) != 1) return 0;
  for (int tc = 1; tc <= T; tc++) {
    int n;
    if (scanf("%d", &n) != 1) break;
    static int a[128];
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    sort(a, a + n);
    int cnt[101] = {0};
    for (int i = 0; i < n; i++) cnt[a[i]]++;
    int cum[101], acc = 0;
    for (int t = 0; t <= 100; t++) { acc += cnt[t]; cum[t] = acc; }
    // minimum number of stacks: for every t, at most t+1 elements with strength <= t per stack
    int k = 1;
    for (int t = 0; t <= 100; t++) {
      int need = (cum[t] + t) / (t + 1);
      if (need > k) k = need;
    }
    // maximum height: one DP, select a feasible stack, keep remaining partitionable into k-1 stacks
    char dp[128];
    memset(dp, 0, sizeof(dp));
    dp[0] = 1;
    int reach = 0;
    int i = 0;
    while (i < n) {
      int t = a[i];
      int j = i;
      while (j < n && a[j] == t) j++;
      for (int e = i; e < j; e++) {
        for (int c = reach; c >= 0; c--) {
          if (dp[c] && a[e] >= c) { dp[c + 1] = 1; if (c + 1 > reach) reach = c + 1; }
        }
      }
      int lb = cum[t] - (k - 1) * (t + 1);
      for (int c = 0; c < lb && c <= reach; c++) dp[c] = 0;
      while (reach > 0 && !dp[reach]) reach--;
      i = j;
    }
    int bestH = reach;
    if (bestH < 1) bestH = 1;
    printf("Case #%d: %d %d\n", tc, k, bestH);
  }
  return 0;
}
