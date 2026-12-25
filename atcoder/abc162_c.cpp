#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int K;
    cin >> K;
    long long ans = 0;
    // For all possible a, b, c in [1, K]
    for (int a = 1; a <= K; ++a) {
        for (int b = 1; b <= K; ++b) {
            int g = gcd(a, b);
            for (int c = 1; c <= K; ++c) {
                ans += gcd(g, c);
            }
        }
    }
    cout << ans << endl;
    return 0;
}
