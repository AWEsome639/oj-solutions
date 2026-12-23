#include <bits/stdc++.h>
using namespace std;

// Beehive numbers are the centered hexagonal numbers:
// 1, 7, 19, 37, 61, ...  with formula 3*k*(k-1) + 1
// We precompute all values that do not exceed 1e9 and answer by lookup.

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    const long long LIMIT = 1000000000LL;

    // Precompute every beehive number up to LIMIT.
    vector<long long> bee;
    for (long long k = 1; ; ++k) {
        long long val = 3LL * k * (k - 1) + 1;
        if (val > LIMIT) break;
        bee.push_back(val);
    }

    long long n;
    while (cin >> n) {
        if (n == -1) break;
        if (binary_search(bee.begin(), bee.end(), n)) {
            cout << "Y\n";
        } else {
            cout << "N\n";
        }
    }

    return 0;
}
