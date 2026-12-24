#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    string out;
    while (cin >> s) {
        if (s == "*") break;
        int n = (int)s.size();
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int j = pi[i - 1];
            while (j > 0 && s[i] != s[j]) j = pi[j - 1];
            if (s[i] == s[j]) ++j;
            pi[i] = j;
        }
        int p = n - pi[n - 1];
        int ans = (n % p == 0) ? (n / p) : 1;
        out += to_string(ans);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
