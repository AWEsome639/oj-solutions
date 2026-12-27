#include <bits/stdc++.h>
// ASCII only comments
// Compute binomial(2n, n) for each test case, n <= 30

using namespace std;

// Function to compute binomial(2n, n) using recurrence
unsigned long long binomial_2n_n(int n) {
    unsigned long long res = 1;
    for (int k = 1; k <= n; ++k) {
        res = res * (n + k) / k;
    }
    return res;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        cout << binomial_2n_n(n) << '\n';
    }
    return 0;
}
