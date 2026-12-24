#include <bits/stdc++.h>
using namespace std;

// Find the maximum integer k such that 2^k <= N
int main() {
    // Read input
    long long N;
    cin >> N;

    // Binary search for k
    int left = 0, right = 60; // 2^60 > 1e18, safe upper bound
    int ans = 0;
    while (left <= right) {
        int mid = (left + right) / 2;
        // Check if 2^mid <= N
        if ((1LL << mid) <= N) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    cout << ans << endl;
    return 0;
}
