#include <bits/stdc++.h>
using namespace std;
int main() {
  int N, T;
  scanf("%d %d", &N, &T);
  vector<pair<int, int>> d(N);
  for (int i = 0; i < N; i++) scanf("%d %d", &d[i].first, &d[i].second);
  sort(d.begin(), d.end());  // by A ascending: the max-A dish of a set can serve as last
  vector<long long> dp(T, 0);  // dp[t] = max value with total eating time <= t, t in [0,T-1]
  long long ans = 0;
  for (int i = 0; i < N; i++) {
    int a = d[i].first, b = d[i].second;
    if (T >= 1) ans = max(ans, dp[T - 1] + b);
    for (int t = T - 1; t >= a; t--) dp[t] = max(dp[t], dp[t - a] + b);
  }
  printf("%lld\n", ans);
  return 0;
}
