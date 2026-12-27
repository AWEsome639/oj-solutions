#include <bits/stdc++.h>
using namespace std;

// Function to compute C(n, k)
int comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    int res = 1;
    for (int i = 1; i <= k; ++i) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

int main() {
    int A, B;
    while (cin >> A >> B) {
        if (A == -1 && B == -1) break;
        int n = A + B;
        int c = comb(n, A);
        if (c == n) {
            cout << A << "+" << B << "=" << n << endl;
        } else {
            cout << A << "+" << B << "!=" << n << endl;
        }
    }
    return 0;
}
