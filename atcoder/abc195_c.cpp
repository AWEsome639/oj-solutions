#include <bits/stdc++.h>
using namespace std;

// Count total commas used when writing numbers from 1 to N
int main() {
    // Read input
    long long N;
    cin >> N;

    // Precompute powers of 10 for digit boundaries
    vector<long long> pow10 = {1};
    for (int i = 1; i <= 18; ++i) {
        pow10.push_back(pow10.back() * 10);
    }

    long long ans = 0;
    // For each group of numbers with d digits (d >= 4)
    // Each group: numbers with d digits have floor((d-1)/3) commas
    // For d = 4~6: 1 comma, d = 7~9: 2 commas, etc.
    for (int d = 4; d <= 18; ++d) {
        long long lower = pow10[d-1];
        if (N < lower) break;
        long long upper = min(N, pow10[d]-1);
        long long count = upper - lower + 1;
        int commas = (d-1)/3;
        ans += count * commas;
    }

    cout << ans << endl;
    return 0;
}
