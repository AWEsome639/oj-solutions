#include <bits/stdc++.h>
using namespace std;

// ASCII-only comments

// Function to process a single test case
string bombstrat(const string& s) {
    int n = s.size();
    string res(n, '0');
    int i = 0;
    while (i < n) {
        if (n - i == 1) {
            res[i] = s[i];
            break;
        }
        if (s[i] == '0') {
            // Copy the rest unchanged
            for (int j = i; j < n; ++j) res[j] = s[j];
            break;
        }
        // s[i] == '1'
        if (s[i + 1] == '1') {
            res[i] = '1';
            // Bitwise NOT of s[i+1..]
            for (int j = i + 1; j < n; ++j)
                res[j] = (s[j] == '0' ? '1' : '0');
            break;
        }
        // s[i..i+1] == "10"
        res[i] = '1';
        res[i + 1] = '1';
        i += 2;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        cout << bombstrat(s) << '\n';
    }
    return 0;
}
