#include <bits/stdc++.h>
using namespace std;

// Function to calculate the number of cards needed for a pyramid of N levels
// Formula: Total cards = N * (3 * N + 1) / 2
long long calculate_cards(long long N, long long MOD) {
    return (N * (3 * N + 1) / 2) % MOD;
}

int main() {
    const long long MOD = 1000007; // Modulo value
    int T; // Number of test cases
    cin >> T;
    
    vector<long long> results(T); // To store results for each test case
    for (int i = 0; i < T; ++i) {
        long long N;
        cin >> N;
        results[i] = calculate_cards(N, MOD);
    }
    
    // Output all results
    for (const auto& result : results) {
        cout << result << endl;
    }
    
    return 0;
}
