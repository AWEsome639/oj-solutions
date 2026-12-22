#include <bits/stdc++.h>
using namespace std;

bool is_palindrome(const string& s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        ++l;
        --r;
    }
    return true;
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    if (!is_palindrome(s)) {
        cout << n << endl;
        return 0;
    }
    bool all_same = true;
    for (int i = 1; i < n; ++i) {
        if (s[i] != s[0]) {
            all_same = false;
            break;
        }
    }
    if (all_same) {
        cout << 0 << endl;
        return 0;
    }
    cout << n - 1 << endl;
    return 0;
}