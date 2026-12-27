#include <bits/stdc++.h>
using namespace std;

// For each test case, find minimal k such that (k+1)*2^(k+1)-1 >= n

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long n;
        cin >> n;
        int k = 0;
        while (true) {
            // Compute (k+1)*2^(k+1) - 1
            // 2^(k+1) can be computed as 1LL << (k+1)
            // Check for overflow: (k+1) * (1LL << (k+1)) may overflow for large k
            // But for n <= 1e10, k will not be too large (k <= 33)
            long long pow2 = 1LL << (k+1);
            long long val = (k+1) * pow2 - 1;
            if (val >= n) {
                cout << k << '\n';
                break;
            }
            ++k;
        }
    }
    return 0;
}
