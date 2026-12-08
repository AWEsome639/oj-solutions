// UOJ #390 【UNR #3】百鸽笼
// Model: column j has a rate-1 Poisson process, removed when full.
// The completion time T_j ~ Gamma(a_j, 1) independently.
// Exactly one cage stays empty <=> that column is the last to become full
// <=> T_i = max_j T_j.
//   ans_i = \int_0^inf f_{Gamma(a_i)}(t) * prod_{j!=i} F_{Gamma(a_j)}(t) dt
// with f = t^{a-1} e^{-t}/(a-1)!  and  F = 1 - e^{-t} E(t), E(t)=sum_{k<a} t^k/k!.
// Inclusion-exclusion over subsets S of the other columns:
//   ans_i = 1/(a_i-1)! * sum_{S,(k_j)_{j in S}} (-1)^{|S|} (prod 1/k_j!)
//                              * (a_i-1+K)! / (1+|S|)^{a_i+K},  K = sum k_j.
// The double sum is a DP over (|S|, K); columns with equal a_i share the answer.
#include <cstdio>
#include <vector>

const int MOD = 998244353;

static long long pw(long long b, long long e) {
  long long r = 1;
  b %= MOD;
  while (e > 0) {
    if (e & 1) r = r * b % MOD;
    b = b * b % MOD;
    e >>= 1;
  }
  return r;
}

int main() {
  int n;
  if (scanf("%d", &n) != 1) return 0;
  std::vector<int> a(n);
  int S = 0;
  for (int i = 0; i < n; ++i) {
    scanf("%d", &a[i]);
    S += a[i];
  }
  int maxF = S + 60;
  std::vector<int> fact(maxF + 1), invfact(maxF + 1);
  fact[0] = 1;
  for (int i = 1; i <= maxF; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
  invfact[maxF] = (int)pw(fact[maxF], MOD - 2);
  for (int i = maxF; i >= 1; --i) invfact[i - 1] = (long long)invfact[i] * i % MOD;

  std::vector<int> ans(n, 0);
  std::vector<char> done(31, 0);
  for (int i = 0; i < n; ++i) {
    int v = a[i];
    if (done[v]) continue;
    done[v] = 1;

    int A = 0;
    for (int j = 0; j < n; ++j)
      if (j != i) A += a[j] - 1;

    // d[s][K] = sum over subsets S (|S| = s) and k_j in [0, a_j-1] with sum k_j = K
    //           of prod 1/k_j!
    std::vector<std::vector<int> > d(n + 1, std::vector<int>(A + 1, 0));
    d[0][0] = 1;
    int cnt = 0, curA = 0;
    for (int j = 0; j < n; ++j) {
      if (j == i) continue;
      ++cnt;
      int aj = a[j];
      int lim = curA;
      for (int s = cnt; s >= 1; --s) {
        int *row = d[s].data();
        const int *prev = d[s - 1].data();
        for (int K = lim; K >= 0; --K) {
          int val = prev[K];
          if (!val) continue;
          for (int k = 0; k <= aj - 1; ++k)
            row[K + k] = (int)((row[K + k] + (long long)val * invfact[k]) % MOD);
        }
      }
      curA += aj - 1;
    }

    long long res = 0;
    for (int s = 0; s <= n - 1; ++s) {
      long long invb = pw(s + 1, MOD - 2);
      long long p = pw(invb, a[i]);  // invb^{a_i + K}, advanced per K
      long long sub = 0;
      for (int K = 0; K <= A; ++K) {
        if (d[s][K])
          sub += (long long)d[s][K] * fact[a[i] - 1 + K] % MOD * p % MOD;
        p = p * invb % MOD;
      }
      sub %= MOD;
      if (s & 1)
        res -= sub;
      else
        res += sub;
    }
    res %= MOD;
    if (res < 0) res += MOD;
    res = res * invfact[a[i] - 1] % MOD;
    for (int j = 0; j < n; ++j)
      if (a[j] == v) ans[j] = (int)res;
  }

  for (int i = 0; i < n; ++i) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
  return 0;
}
