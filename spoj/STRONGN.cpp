#include <bits/stdc++.h>
using namespace std;

// Precompute factorials of digits 0-9
unsigned long long fact[10];

int main() {
    // Compute factorials
    fact[0] = 1;
    for (int i = 1; i <= 9; ++i) fact[i] = fact[i-1] * i;

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        // Compute sum of factorials of digits
        unsigned long long sum = 0;
        for (char c : s) sum += fact[c - '0'];
        // Convert s to unsigned long long
        unsigned long long n = 0;
        for (char c : s) n = n * 10 + (c - '0');
        if (sum == n) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
