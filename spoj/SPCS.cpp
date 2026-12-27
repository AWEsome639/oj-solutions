#include <bits/stdc++.h>
using namespace std;

// Run-length encode: returns vector of chars (run heads)
vector<char> run_heads(const string& s) {
    vector<char> heads;
    for (char c : s) {
        if (heads.empty() || c != heads.back()) {
            heads.push_back(c);
        }
    }
    return heads;
}

// Check if vector is palindrome
bool is_palindrome(const vector<char>& v) {
    int n = v.size();
    for (int i = 0; i < n / 2; ++i) {
        if (v[i] != v[n - 1 - i]) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        vector<char> heads = run_heads(s);
        if (is_palindrome(heads)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
