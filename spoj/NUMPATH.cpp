#include <bits/stdc++.h>
using namespace std;

// Function to compute C(n, k) = n! / (k! * (n-k)!)
long long comb(int n, int k) {
    if (k > n - k) k = n - k; // Use symmetry
    long long res = 1;
    for (int i = 1; i <= k; ++i) {
        res *= n - k + i;
        res /= i;
    }
    return res;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int R, C;
        cin >> R >> C;
        cout << comb(R + C - 2, R - 1) << '\n';
    }
    return 0;
}
