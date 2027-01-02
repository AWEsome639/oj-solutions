#include <bits/stdc++.h>
#include <numeric>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const ll MOD = 998244353;
ll pw(ll b, ull e, ll m) {
  b %= m;
  ll r = 1 % m;
  while (e) {
    if (e & 1) r = (__int128)r * b % m;
    b = (__int128)b * b % m;
    e >>= 1;
  }
  return r;
}
ll phi(ll n) {
  ll r = n, m = n;
  for (ll p = 2; p * p <= m; p++) {
    if (m % p == 0) {
      while (m % p == 0) m /= p;
      r -= r / p;
    }
  }
  if (m > 1) r -= r / m;
  return r;
}
bool coprime10(ll n) { return n % 2 != 0 && n % 5 != 0; }
ll order10(ll n) {
  ll ph = phi(n), o = ph, m = ph;
  for (ll p = 2; p * p <= m; p++) {
    if (m % p == 0) {
      while (m % p == 0) m /= p;
      while (o % p == 0 && pw(10, o / p, n) == 1) o /= p;
    }
  }
  if (m > 1) {
    while (o % m == 0 && pw(10, o / m, n) == 1) o /= m;
  }
  return o;
}
int main() {
  ll A, B, K;
  scanf("%lld %lld %lld", &A, &B, &K);
  if (!coprime10(A)) {
    puts("-1");
    return 0;
  }
  ll g = order10(A);
  ll q = 0;
  if (coprime10(B)) {
    ll m = order10(B);
    if (g % m == 0) {
      puts("-1");
      return 0;
    }
    ll gg = std::gcd(g, m);
    q = m / gg;
  }
  if (q <= 1) q = 0;
  ull t;
  if (q == 0) {
    t = (ull)K;
  } else {
    ull lo = 1, hi = (ull)2 * (ull)K + 10;
    while (lo < hi) {
      ull mid = lo + (hi - lo) / 2;
      ull c = mid - mid / (ull)q;
      if (c >= (ull)K)
        hi = mid;
      else
        lo = mid + 1;
    }
    t = lo;
  }
  ull k = t * (ull)g;
  ll res = (pw(10, k, MOD) - 1 + MOD) % MOD;
  printf("%lld\n", res);
  return 0;
}
