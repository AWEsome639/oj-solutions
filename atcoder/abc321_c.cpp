#include <bits/stdc++.h>
using namespace std;

// ABC321 C: a positive integer whose decimal digits strictly decrease.
// Any non-empty subset of digits {0..9}, written in decreasing order, gives
// exactly one such number, except the subset {0} which gives zero (not positive).
// There are 2^10 - 1 - 1 = 1022 valid numbers, all fitting in long long.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    cin >> K;
    vector<long long> nums;
    for (int mask = 1; mask < (1 << 10); ++mask) {
        if ((mask & ~1) == 0) continue; // only digit 0 -> number 0, not positive
        long long num = 0;
        for (int d = 9; d >= 0; --d) {
            if (mask & (1 << d)) num = num * 10 + d;
        }
        nums.push_back(num);
    }
    sort(nums.begin(), nums.end());
    cout << nums[K - 1] << '\n';
    return 0;
}
