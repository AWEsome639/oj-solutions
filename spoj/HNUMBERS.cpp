// HNUMBERS - HNumbers
// Count integers in [1, M] coprime with N. gcd(N, A) == 1  <=>  lcm(N, A) = N*A.
#include <cstdio>
#include <vector>
using namespace std;

const int MAXV = 100000;
int spf[MAXV + 1];

void sieve() {
  for (int i = 2; i <= MAXV; ++i) spf[i] = i;
  for (int i = 2; (long long)i * i <= MAXV; ++i) {
    if (spf[i] == i) {
      for (int j = i * i; j <= MAXV; j += i) {
        if (spf[j] == j) spf[j] = i;
      }
    }
  }
}

vector<int> distinctPrimeFactors(int n) {
  vector<int> p;
  while (n > 1) {
    int q = spf[n];
    p.push_back(q);
    while (n % q == 0) n /= q;
  }
  return p;
}

int main() {
  sieve();
  int Q;
  scanf("%d", &Q);
  while (Q--) {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<int> p = distinctPrimeFactors(N);
    int k = (int)p.size();
    long long ans = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
      long long prod = 1;
      int bits = 0;
      bool tooBig = false;
      for (int i = 0; i < k; ++i) {
        if (mask >> i & 1) {
          ++bits;
          prod *= p[i];
          if (prod > M) { tooBig = true; break; }
        }
      }
      if (tooBig) continue;
      if (bits & 1) ans -= M / prod;
      else ans += M / prod;
    }
    printf("%lld\n", ans);
  }
  return 0;
}
