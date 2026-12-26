#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    long long L, R;
    cin >> L >> R;

    // If the range is at least 2019, answer is 0
    if (R - L >= 2019) {
        cout << 0 << endl;
        return 0;
    }

    // Otherwise, brute force all pairs in [L, R]
    int ans = 2019;
    for (long long i = L; i < R; ++i) {
        for (long long j = i + 1; j <= R; ++j) {
            int val = int((i % 2019) * (j % 2019) % 2019);
            if (val < ans) ans = val;
        }
    }
    cout << ans << endl;
    return 0;
}
