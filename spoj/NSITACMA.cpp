#include <bits/stdc++.h>
using namespace std;

// NSITACMA - digit property in base N
// For a digit d (2 <= d <= N-1) in base N, some multiple of d has digit sum
// divisible by d  <=>  d divides (N-1).
// So the answer for a given N is the number of divisors of (N-1) that are
// >= 2, i.e. tau(N-1) - 1.

static const int MAXV = 100000; // N <= 100000, so N-1 <= 99999

int main() {
    // Precompute the divisor-count function tau for all values up to MAXV.
    static int tau[MAXV + 1];
    for (int i = 0; i <= MAXV; ++i) tau[i] = 0;
    for (int i = 1; i <= MAXV; ++i) {
        for (int j = i; j <= MAXV; j += i) {
            ++tau[j];
        }
    }

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    string out;
    out.reserve(static_cast<size_t>(T) * 8);
    for (int t = 0; t < T; ++t) {
        long long N;
        if (!(cin >> N)) break;
        long long m = N - 1; // m >= 2 since N >= 3
        long long ans;
        if (m >= 1 && m <= MAXV) {
            ans = static_cast<long long>(tau[static_cast<int>(m)]) - 1;
        } else {
            // Fallback (should not happen with the given constraints):
            // factorize m directly.
            long long cnt = 1;
            for (long long p = 2; p * p <= m; ++p) {
                if (m % p == 0) {
                    long long e = 0;
                    while (m % p == 0) { m /= p; ++e; }
                    cnt *= (e + 1);
                }
            }
            if (m > 1) cnt *= 2;
            ans = cnt - 1;
        }
        if (ans < 0) ans = 0;
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
