#include <bits/stdc++.h>
using namespace std;

// Count number of entries in N-th row of Pascal's triangle divisible by P
// By Lucas theorem, number of entries NOT divisible by P is prod of (d_i+1) over base-P digits d_i of N
// So answer is (N+1) - prod

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long N;
        int P;
        cin >> N >> P;
        long long tmp = N;
        long long prod = 1;
        if (P == 2) {
            // Special case: base-2, prod = number of 1-bits + 1
            // But general code works fine
        }
        while (tmp > 0) {
            int d = tmp % P;
            prod *= (d + 1);
            tmp /= P;
        }
        // Don't forget the highest digit if N==0
        // But for N==0, prod=1, (N+1)-prod=0
        cout << (N + 1) - prod << '\n';
    }
    return 0;
}
