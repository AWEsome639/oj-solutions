/* PONY5 - Teaming up for the competition
 * Largest X such that every given number is congruent modulo X.
 * X = gcd of all differences from the first number. If gcd is 0 (all equal
 * or a single pony), X is unbounded -> "I can't count that high".
 */
#include <cstdio>
#include <cstdlib>
using namespace std;

static long long gcdll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        char c1[16], c2[16];
        int N;
        scanf("%s %s %d", c1, c2, &N);
        long long first;
        scanf("%lld", &first);
        long long g = 0;
        for (int i = 1; i < N; i++) {
            long long x;
            scanf("%lld", &x);
            g = gcdll(g, x - first);
        }
        if (g == 0) {
            printf("Case #%d: I can't count that high\n", tc);
        } else {
            printf("Case #%d: %lld\n", tc, g);
        }
    }
    return 0;
}
