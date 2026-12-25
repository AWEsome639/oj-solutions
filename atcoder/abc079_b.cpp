#include <bits/stdc++.h>
using namespace std;

// Lucas numbers: L_0 = 2, L_1 = 1, L_n = L_{n-1} + L_{n-2} for n >= 2

int main() {
    int N;
    cin >> N;
    // Use 64-bit integer to avoid overflow
    long long l0 = 2, l1 = 1;
    if (N == 0) {
        cout << l0 << endl;
    } else if (N == 1) {
        cout << l1 << endl;
    } else {
        long long ln;
        for (int i = 2; i <= N; ++i) {
            ln = l0 + l1;
            l0 = l1;
            l1 = ln;
        }
        cout << l1 << endl;
    }
    return 0;
}
