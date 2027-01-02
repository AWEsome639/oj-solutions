#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;
int main() {
  int N, Q;
  scanf("%d %d", &N, &Q);
  vector<ll> A(N + 1), B(N + 1), p(N + 1, 0);
  for (int i = 1; i <= N; i++) scanf("%lld", &A[i]);
  for (int i = 1; i <= N; i++) scanf("%lld", &B[i]);
  for (int i = 2; i <= N; i++) p[i] = p[i - 1] + A[i - 1];
  ll L = p[N] + A[N];
  vector<ll> P1(N + 2, INF), P3(N + 2, INF), S1(N + 2, INF), S3(N + 2, INF);
  for (int i = 1; i <= N; i++) {
    P1[i] = min(P1[i - 1], B[i] - p[i]);
    P3[i] = min(P3[i - 1], B[i] + p[i]);
  }
  for (int i = N; i >= 1; i--) {
    S1[i] = min(S1[i + 1], B[i] - p[i]);
    S3[i] = min(S3[i + 1], B[i] + p[i]);
  }
  auto ringDistFor = [&](int u, int v) {
    ll d = llabs(p[u] - p[v]);
    return min(d, L - d);
  };
  // g[v] = min_i ( B_i + ringDist(v, i) )
  auto gOf = [&](int v) {
    ll x = p[v];
    int k = (int)(upper_bound(p.begin() + 1, p.begin() + N + 1, x) - p.begin()) - 1;
    ll a1 = INF;
    if (k >= 1) a1 = min(a1, x + P1[k]);
    if (k + 1 <= N) a1 = min(a1, -x + S3[k + 1]);
    ll a2 = INF;
    if (k >= 1) a2 = min(a2, -x + P3[k]);
    if (k + 1 <= N) a2 = min(a2, x + S1[k + 1]);
    a2 += L;
    return min(a1, a2);
  };
  string out;
  out.reserve((size_t)Q * 16);
  char buf[32];
  for (int q = 0; q < Q; q++) {
    int S, T;
    scanf("%d %d", &S, &T);
    ll ans;
    if (S == N + 1)
      ans = gOf(T);
    else if (T == N + 1)
      ans = gOf(S);
    else
      ans = min(ringDistFor(S, T), gOf(S) + gOf(T));
    sprintf(buf, "%lld\n", ans);
    out += buf;
  }
  fputs(out.c_str(), stdout);
  return 0;
}
