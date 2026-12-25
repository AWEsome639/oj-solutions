#include <bits/stdc++.h>
using namespace std;

// ABC198 B: prepending zero or more '0's to decimal string s yields a
// palindrome iff the string left after removing all trailing zeros (keeping
// at least one character) is a palindrome: those trailing zeros must pair with
// the prepended leading zeros, and the remaining middle part must be symmetric.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    while (s.size() > 1 && s.back() == '0') s.pop_back();
    string t = s;
    reverse(t.begin(), t.end());
    cout << (s == t ? "Yes\n" : "No\n");
    return 0;
}
