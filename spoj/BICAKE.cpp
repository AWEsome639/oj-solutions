#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    while (cin >> n) {
        long long lo = 0, hi = 10000000; // enough for n < 8e12 + 3e6
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            // max pieces with mid cuts: mid*(mid+1)/2 + 1
            if (mid * (mid + 1) / 2 + 1 >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        cout << lo << "\n";
    }

    return 0;
}
