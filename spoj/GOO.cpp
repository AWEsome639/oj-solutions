#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        // Number of n-bit numbers with first bit 1: 2^(n-1)
        long long cnt = 1LL << (n - 1);
        // Total number of 1's in all such numbers:
        // For each number, first bit is always 1 (cnt times)
        // For each of the remaining (n-1) bits, in all numbers, half are 1's
        // So, total = cnt (for first bit) + (n-1)*(cnt/2)
        long long ones = cnt + (n - 1) * (cnt / 2);
        cout << cnt << " " << ones << endl;
    }
    return 0;
}
