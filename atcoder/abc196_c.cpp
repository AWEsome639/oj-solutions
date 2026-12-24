#include <bits/stdc++.h>
using namespace std;

// Function to count numbers x (1 <= x <= N) such that
// x has even number of digits and its first and second halves are equal
int main() {
    // Read input
    long long N;
    cin >> N;

    long long ans = 0;

    // For even digit length: 2, 4, 6, 8, 10, 12 (since N < 1e12)
    for (int d = 2; d <= 12; d += 2) {
        int half = d / 2;
        // Lower bound for the first half: 10^{half-1}
        long long l = 1;
        for (int i = 1; i < half; ++i) l *= 10;
        // Upper bound for the first half: 10^{half} - 1
        long long r = l * 10 - 1;

        // For each possible first half, construct the number and check if <= N
        // The number is: s = first_half * 10^{half} + first_half
        long long base = 1;
        for (int i = 0; i < half; ++i) base *= 10;

        // The largest first_half such that s <= N:
        // first_half <= (N - first_half) / base
        // But easier: for first_half in [l, r], if s <= N, count it

        // The maximum first_half such that s <= N
        long long max_first_half = min(r, N / (base + 1));

        if (max_first_half >= l) {
            ans += max_first_half - l + 1;
        }
    }

    cout << ans << endl;
    return 0;
}
