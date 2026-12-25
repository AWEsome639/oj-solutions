#include <bits/stdc++.h>
using namespace std;

// abc053_b A-Z String: find the maximum length of a substring that starts
// with 'A' and ends with 'Z'.  To maximize the length we take the leftmost
// 'A' and the rightmost 'Z'; the guarantee that some valid substring exists
// implies leftmostA <= rightmostZ.  The gpt-4.1 draft enumerated every 'A'
// with a nested scan from the right (O(N^2) worst case, too slow for N=2e5),
// so this is rewritten as a single O(N) scan.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    int firstA = -1, lastZ = -1;
    for (int i = 0; i < n; ++i) if (s[i] == 'A') { firstA = i; break; }
    for (int i = n - 1; i >= 0; --i) if (s[i] == 'Z') { lastZ = i; break; }
    cout << (lastZ - firstA + 1) << '\n';
    return 0;
}
