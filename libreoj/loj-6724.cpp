#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
static vector<int> primes;
static const int LIM = 3200;
inline ll rd() {
    ll x = 0; int c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    char mark[LIM + 1] = {0};
    for (int i = 2; i <= LIM; i++) {
        if (!mark[i]) {
            primes.push_back(i);
            for (long long j = (long long)i * i; j <= LIM; j += i) mark[j] = 1;
        }
    }
    int n = (int)rd();
    for (int i = 0; i < n; i++) {
        ll p = rd(), x = rd();
        ll ans = 1, q = p;
        if (p == 1) { puts("1"); continue; }
        for (size_t k = 0; k < primes.size() && (ll)primes[k] * primes[k] <= q; k++) {
            int d = primes[k];
            if (q % d) continue;
            q /= d;
            ll xm = x % d;
            if (d % 4 == 1) ans *= xm == 0 ? (2LL * d - 1) : (ll)(d - 1);
            else ans *= xm == 0 ? 1LL : (ll)(d + 1);
        }
        if (q > 1) {
            ll xm = x % q;
            if (q % 4 == 1) ans *= xm == 0 ? (2LL * q - 1) : (q - 1);
            else ans *= xm == 0 ? 1LL : (q + 1);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
