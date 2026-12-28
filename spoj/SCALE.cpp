#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long X;
    cin >> N >> X;

    vector<int> A, B;
    long long x = X;
    int pos = 0;

    while (x > 0) {
        if (pos >= N) {
            cout << -1 << "\n";
            return 0;
        }
        int r = x % 3;
        if (r == 0) {
            x /= 3;
        } else if (r == 1) {
            B.push_back(pos + 1);
            x = (x - 1) / 3;
        } else { // r == 2
            A.push_back(pos + 1);
            x = (x + 1) / 3;
        }
        pos++;
    }

    // Check leftover x == 0 but pos may be > N? Actually loop stops when x==0.
    // But if x==0 and pos > N, no issue because no more digits.
    // However, if x==0 but pos == N and there was a carry? Not possible.
    // But we must also check if any digit beyond N-1 was set? Already checked in loop.

    // Print A
    for (size_t i = 0; i < A.size(); ++i) {
        if (i) cout << " ";
        cout << A[i];
    }
    cout << "\n";

    // Print B
    for (size_t i = 0; i < B.size(); ++i) {
        if (i) cout << " ";
        cout << B[i];
    }
    cout << "\n";

    return 0;
}
