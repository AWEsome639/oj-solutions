#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        int n = (int)s.size();

        string r(s.rbegin(), s.rend());
        string t = r + "#" + s;

        int m = (int)t.size();
        vector<int> pi(m, 0);

        for (int i = 1; i < m; ++i) {
            int j = pi[i - 1];
            while (j > 0 && t[i] != t[j]) {
                j = pi[j - 1];
            }
            if (t[i] == t[j]) {
                ++j;
            }
            pi[i] = j;
        }

        // pi[m - 1] is the length of the longest palindromic suffix of s.
        int keep = pi[m - 1];

        string ans = s;
        for (int i = n - keep - 1; i >= 0; --i) {
            ans.push_back(s[i]);
        }

        cout << ans << '\n';
    }

    return 0;
}
