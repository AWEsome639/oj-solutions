#include <bits/stdc++.h>
using namespace std;

// Function to compute integer square root of n
long long isqrt(long long n) {
    long long x = sqrt((long double)n);
    while (x * x > n) --x;
    while ((x + 1) * (x + 1) <= n) ++x;
    return x;
}

int main() {
    // Read input
    long long N;
    cin >> N;

    long long ans = N - 1; // Maximum possible moves (from (1,1) to (1,N) or (N,1))
    long long sq = isqrt(N);

    for (long long i = 1; i <= sq; ++i) {
        if (N % i == 0) {
            long long j = N / i;
            // Moves needed to reach (i, j): (i-1) downs + (j-1) rights = i + j - 2
            ans = min(ans, i + j - 2);
        }
    }

    cout << ans << endl;
    return 0;
}
