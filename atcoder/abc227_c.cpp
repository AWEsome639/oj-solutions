#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input N
    long long N;
    cin >> N;

    long long ans = 0;

    // Loop over A from 1 to cube root of N
    for (long long A = 1; A * A * A <= N; ++A) {
        // For each A, loop over B from A to sqrt(N/A)
        long long maxB = (long long)sqrt(N / A);
        for (long long B = A; B <= maxB; ++B) {
            // For each (A,B), C can be from B up to N/(A*B)
            long long maxC = N / (A * B);
            if (maxC < B) continue;
            ans += maxC - B + 1;
        }
    }

    // Output the answer
    cout << ans << endl;
    return 0;
}
