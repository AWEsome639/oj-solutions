#include <bits/stdc++.h>
using namespace std;

// Recursive function to compute the greatest common divisor (GCD) of two integers.
// Precondition: a >= 0, b >= 0, not both zero.
// Postcondition: returns the largest integer d such that d divides both a and b.
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Reads input and processes all test cases.
void solve() {
    int t;
    cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        cout << gcd(a, b) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
