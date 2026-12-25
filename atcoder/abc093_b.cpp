#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    long long A, B;
    int K;
    cin >> A >> B >> K;

    set<long long> ans; // Use set to avoid duplicates and keep order

    // Add K smallest numbers in [A, B]
    for (long long i = 0; i < K; ++i) {
        long long x = A + i;
        if (x > B) break;
        ans.insert(x);
    }

    // Add K largest numbers in [A, B]
    for (long long i = 0; i < K; ++i) {
        long long x = B - i;
        if (x < A) break;
        ans.insert(x);
    }

    // Output in ascending order
    for (long long x : ans) {
        cout << x << '\n';
    }

    return 0;
}
