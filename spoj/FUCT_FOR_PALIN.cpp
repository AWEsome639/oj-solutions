#include <bits/stdc++.h>
using namespace std;

bool is_palindrome(string &s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++; r--;
    }
    return true;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        string n;
        cin >> n;
        int i = n.size() - 1;
        while (i >= 0 && n[i] == '0') --i;
        string s = n.substr(0, i + 1);
        if (is_palindrome(s))
            cout << "YES\n";
        else
            cout << "NO\n";
    }
    return 0;
}