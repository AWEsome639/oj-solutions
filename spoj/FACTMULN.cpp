/* FACTMULN - Product of factorials (easy)
   min i such that n | F(i), F(i) = prod_{j<=i} j!
   v_p(F(i)) = sum_{t>=1} S(i, p^t), S(i,m) = sum_{j<=i} floor(j/m)
*/
#include <cstdio>
#include <vector>
using namespace std;

static const int LIM = 31623;
static vector<int> primes;

void sieve() {
    vector<char> comp(LIM + 1, 0);
    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = 1;
        }
    }
}

/* sum_{j=1..i} floor(j/m) */
static long long sumFloor(long long i, long long m) {
    long long q = i / m, rem = i % m;
    return m * q * (q - 1) / 2 + q * (rem + 1);
}

/* v_p(F(i)), capped at cap+1 */
static long long valP(long long i, long long p, long long cap) {
    long long tot = 0;
    long long pw = p;
    while (pw <= i) {
        tot += sumFloor(i, pw);
        if (tot >= cap) return cap;
        if (pw > i / p) break;
        pw *= p;
    }
    return tot;
}

int main() {
    sieve();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long n;
        scanf("%lld", &n);
        if (n == 1) { printf("1\n"); continue; }
        long long tmp = n;
        long long best = 1;
        for (int id = 0; id < (int)primes.size(); id++) {
            long long p = primes[id];
            if (p * p > tmp) break;
            if (tmp % p) continue;
            long long a = 0;
            while (tmp % p == 0) { tmp /= p; a++; }
            /* binary search minimal i in [1, n] with v_p(F(i)) >= a */
            long long lo = 1, hi = n;
            while (lo < hi) {
                long long mid = lo + (hi - lo) / 2;
                if (valP(mid, p, a) >= a) hi = mid; else lo = mid + 1;
            }
            if (lo > best) best = lo;
        }
        if (tmp > 1) {
            /* remaining large prime, exponent 1 */
            long long p = tmp;
            long long lo = 1, hi = n;
            while (lo < hi) {
                long long mid = lo + (hi - lo) / 2;
                if (valP(mid, p, 1) >= 1) hi = mid; else lo = mid + 1;
            }
            if (lo > best) best = lo;
        }
        printf("%lld\n", best);
    }
    return 0;
}
