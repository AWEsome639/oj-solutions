#include <bits/stdc++.h>
using namespace std;

bool check(string s) {
    int n = s.size();
    // A regular bracket sequence must have even length
    if (n % 2) return false;
    // At most one way to make non-regular
    // Try minimal and maximal "open" brackets
    int lo = 0, hi = 0;
    for (char c : s) {
        if (c == '(') {
            lo++;
            hi++;
        } else if (c == ')') {
            lo--;
            hi--;
        } else {
            // '?' can be '(' or ')'
            lo--;   // as ')'
            hi++;   // as '('
        }
        lo = max(lo, 0); // can't have negative open
        if (hi < 0) return false; // too many ')'
    }
    return lo == 0;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        string s;
        cin >> s;
        cout << (check(s) ? "YES" : "NO") << '\n';
    }
    return 0;
}