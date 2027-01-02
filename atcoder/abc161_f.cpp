#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// does the process end at 1 for this K?
bool ok(ll n, ll k) {
  while (n >= k) {
    if (n % k == 0)
      n /= k;
    else
      n %= k;
  }
  return n == 1;
}
int main() {
  ll N;
  scanf("%lld", &N);
  set<ll> good;
  // K not dividing N: pure subtraction, ends at N mod K, so need K | N-1
  ll M = N - 1;
  for (ll d = 2; d * d <= M; d++) {
    if (M % d == 0) {
      good.insert(d);
      good.insert(M / d);
    }
  }
  if (M >= 2) good.insert(M);
  for (ll d = 2; d * d <= N; d++) {
    if (N % d == 0) {
      if (ok(N, d)) good.insert(d);
      ll e = N / d;
      if (e >= 2 && ok(N, e)) good.insert(e);
    }
  }
  if (N >= 2 && ok(N, N)) good.insert(N);
  printf("%d\n", (int)good.size());
  return 0;
}
