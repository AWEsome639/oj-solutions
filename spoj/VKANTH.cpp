#include <bits/stdc++.h>
using namespace std;

// Pure ASCII C++14 solution

int main() {
    int t;
    cin >> t;
    while (t--) {
        string D;
        cin >> D;
        int n = D.size();
        vector<int> B(n, 0);
        // D[-1] = 0
        int prev = 0;
        for (int i = 0; i < n; ++i) {
            int curr = D[i] - '0';
            int bit = curr - prev;
            // bit must be 0 or 1
            B[i] = bit;
            prev = curr;
        }
        // Now, B is the binary representation (MSB left)
        // Convert to unsigned long long (fits in 64 bits)
        unsigned long long A = 0;
        for (int i = 0; i < n; ++i) {
            A = (A << 1) | B[i];
        }
        cout << A << '\n';
    }
    return 0;
}
