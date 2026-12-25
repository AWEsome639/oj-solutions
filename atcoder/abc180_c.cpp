#include <bits/stdc++.h>
using namespace std;

// Function to find all divisors of n
int main() {
    // Read input
    long long N;
    cin >> N;

    vector<long long> small, large;

    // Loop from 1 to sqrt(N)
    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            small.push_back(i);
            if (i != N / i) {
                large.push_back(N / i);
            }
        }
    }

    // Output divisors in ascending order
    for (auto x : small) cout << x << '\n';
    reverse(large.begin(), large.end());
    for (auto x : large) cout << x << '\n';

    return 0;
}
