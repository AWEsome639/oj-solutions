#include <bits/stdc++.h>
using namespace std;

// This function computes n choose k (nCk) using iterative multiplication
long long comb(int n, int k) {
    // C(n, k) = n! / (k! * (n-k)!)
    // We compute it as: n*(n-1)*...*(n-k+1) / k!
    if (k < 0 || k > n) return 0;
    long long res = 1;
    for (int i = 1; i <= k; ++i) {
        res *= n - i + 1;
        res /= i;
    }
    return res;
}

int main() {
    int L;
    cin >> L;
    // We need to cut at 11 positions to get 12 bars, each of length at least 1
    // Let x1 + x2 + ... + x12 = L, xi >= 1
    // Let yi = xi - 1 >= 0, so y1 + ... + y12 = L - 12
    // Number of non-negative integer solutions: C(L-1, 11)
    cout << comb(L - 1, 11) << endl;
    return 0;
}
