/* ARRPRM - Prime is fun
 * Pick zero or more disjoint subarrays such that each subarray has a prime
 * length, and no two chosen subarrays are adjacent (at least one skipped
 * element between them). Maximize the sum of the selected elements.
 * All elements are positive.
 *
 * dp[i] = best answer for the first i elements (1-indexed).
 *  - skip i: dp[i] = dp[i-1]
 *  - take a prime-length block ending at i, length p:
 *      block = a[i-p+1 .. i]; the previous block ends at most i-p-1,
 *      so candidate = dp[i-p-1] + sum(block) (dp[-1] = 0).
 */
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 2000;

int main() {
    vector<bool> isPrime(MAXN + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXN; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXN; j += i) isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= MAXN; i++) {
        if (isPrime[i]) primes.push_back(i);
    }

    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<long long> a(n + 1, 0), pfx(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            scanf("%lld", &a[i]);
            pfx[i] = pfx[i - 1] + a[i];
        }

        vector<long long> dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1];  /* skip element i */
            for (int k = 0; k < (int)primes.size(); k++) {
                int p = primes[k];
                if (p > i) break;
                long long prev = (i - p - 1 >= 0) ? dp[i - p - 1] : 0;
                long long cand = prev + (pfx[i] - pfx[i - p]);
                if (cand > dp[i]) dp[i] = cand;
            }
        }
        printf("%lld\n", dp[n]);
    }
    return 0;
}
