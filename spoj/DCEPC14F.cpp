// DCEPC14F - The Toy Store
// Count ordered stacks of exactly K Lego pieces whose total height is X mod M.
// Each kind has infinite supply; kinds sharing a height are counted separately.
// cnt[v] = number of kinds with height % M == v. Adding one piece is a cyclic
// convolution on Z_M, so the K-piece result is cnt^K under cyclic convolution.
// Polynomial exponentiation modulo x^M - 1.
#include <iostream>
#include <vector>
using namespace std;

static const long long MOD = 1000000007;

vector<long long> cyclicConv(const vector<long long>& a, const vector<long long>& b, int m) {
  vector<long long> c(m, 0);
  for (int i = 0; i < m; ++i) {
    if (a[i] == 0) continue;
    for (int j = 0; j < m; ++j) {
      if (b[j] == 0) continue;
      c[(i + j) % m] = (c[(i + j) % m] + a[i] * b[j]) % MOD;
    }
  }
  return c;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  cin >> T;
  while (T--) {
    int N;
    cin >> N;
    vector<long long> h(N);
    for (int i = 0; i < N; ++i) cin >> h[i];
    int M;
    long long K, X;
    cin >> M >> K >> X;
    vector<long long> cnt(M, 0);
    for (int i = 0; i < N; ++i) {
      int v = (int)(h[i] % M);
      cnt[v]++;
    }
    int target = (int)((X % M + M) % M);
    vector<long long> res(M, 0), base = cnt;
    res[0] = 1;
    long long e = K;
    while (e > 0) {
      if (e & 1LL) res = cyclicConv(res, base, M);
      base = cyclicConv(base, base, M);
      e >>= 1;
    }
    cout << res[target] % MOD << '\n';
  }
  return 0;
}
