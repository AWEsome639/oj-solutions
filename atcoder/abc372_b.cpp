#include <bits/stdc++.h>
using namespace std;

// This program finds N and a sequence A such that sum of 3^{A_i} = M,
// with 1 <= N <= 20, 0 <= A_i <= 10.

int main() {
    int M;
    cin >> M;

    // Precompute powers of 3 up to 3^10
    vector<int> pow3(11, 1);
    for (int i = 1; i <= 10; ++i) {
        pow3[i] = pow3[i-1] * 3;
    }

    vector<int> A;
    // Greedy: for each exponent from 10 down to 0, use as many as possible
    for (int exp = 10; exp >= 0; --exp) {
        while (M >= pow3[exp]) {
            M -= pow3[exp];
            A.push_back(exp);
        }
    }

    // Output
    cout << A.size() << '\n';
    for (size_t i = 0; i < A.size(); ++i) {
        cout << A[i] << (i+1 == A.size() ? '\n' : ' ');
    }
    return 0;
}
