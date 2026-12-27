#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers (Euclidean algorithm)
int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int M, N;
    while (cin >> M >> N) {
        if (M == 0 && N == 0) break;
        int g = gcd(M, N);
        // (M-1)/g: number of boundary points (excluding corners) on vertical sides per segment
        // (N-1)/g: number of boundary points (excluding corners) on horizontal sides per segment
        // Each such point has 2 directions, but the formula already accounts for all
        int ans = 4 * ((M - 1) / g + (N - 1) / g);
        cout << ans << '\n';
    }
    return 0;
}
