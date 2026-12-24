#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int P;
    cin >> P;

    // Precompute factorials from 1! to 10!
    vector<int> fact(11, 1);
    for (int i = 1; i <= 10; ++i) {
        fact[i] = fact[i-1] * i;
    }

    int ans = 0;
    // Start from largest coin (10!) down to 1!
    for (int i = 10; i >= 1; --i) {
        int use = min(P / fact[i], 100); // At most 100 coins of each type
        ans += use;
        P -= use * fact[i];
    }

    cout << ans << endl;
    return 0;
}
