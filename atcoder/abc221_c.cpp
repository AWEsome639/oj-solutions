#include <bits/stdc++.h>
using namespace std;

// ABC221 C: choose which of the two numbers each digit belongs to.
// For a fixed group of digits, its value is maximised by placing the digits in
// descending order, and since both factors are positive, maximizing each factor
// independently maximizes their product. Sort all digits descending; any subset
// keeps that order. Enumerate all 2^n non-trivial subsets (n<=9 for N<=1e9).
// A group made only of zeros yields 0 and cannot beat a valid positive split
// (the input guarantees at least two non-zero digits, so a valid split exists).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    vector<int> d;
    for (char ch : s) d.push_back(ch - '0');
    int n = (int)d.size();
    sort(d.begin(), d.end(), greater<int>());
    long long ans = 0;
    int full = (1 << n) - 1;
    for (int mask = 1; mask < full; ++mask) {
        long long x = 0, y = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) x = x * 10 + d[i];
            else y = y * 10 + d[i];
        }
        ans = max(ans, x * y);
    }
    cout << ans << '\n';
    return 0;
}
