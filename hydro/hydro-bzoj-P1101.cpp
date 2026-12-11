// BZOJ 1101 [POI2007] Zap
// For each query (a,b,d): count pairs (x,y) with 1<=x<=a, 1<=y<=b
// and gcd(x,y)=d.
// Put A=a/d, B=b/d.  The answer is
//   sum_{i=1}^{min(A,B)} mu(i) * floor(A/i) * floor(B/i).
// Sieve mu up to 50000, build prefix sums, then evaluate each query
// with division blocks (floor values are constant on each block).
#include <cstdio>
#include <algorithm>
using namespace std;

const int MAXN = 50000;

int mu[MAXN + 1];
int pref[MAXN + 1];
int primes[MAXN + 1];
int pcnt;
bool composite[MAXN + 1];

void buildMu() {
    mu[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        if (!composite[i]) {
            primes[pcnt++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pcnt && i * primes[j] <= MAXN; ++j) {
            int p = primes[j];
            composite[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }
    for (int i = 1; i <= MAXN; ++i) {
        pref[i] = pref[i - 1] + mu[i];
    }
}

int main() {
    buildMu();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int a, b, d;
        scanf("%d%d%d", &a, &b, &d);
        int A = a / d;
        int B = b / d;
        if (A > B) {
            int t = A;
            A = B;
            B = t;
        }
        long long ans = 0;
        for (int l = 1, r; l <= A; l = r + 1) {
            int qa = A / l;
            int qb = B / l;
            r = min(A / qa, B / qb);
            long long cnt = (long long)(pref[r] - pref[l - 1]);
            ans += cnt * qa * qb;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
