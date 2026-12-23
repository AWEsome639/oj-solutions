#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        string s;
        cin >> s;
        int n = (int)s.size();

        if (n <= 1) {
            cout << 0 << '\n';
            continue;
        }

        // dp0: LPS for substrings of length len-2
        // dp1: LPS for substrings of length len-1
        // dp2: buffer for substrings of length len
        vector<int> dp0(n, 0), dp1(n, 1), dp2(n, 0);
        int *a = dp0.data();
        int *b = dp1.data();
        int *c = dp2.data();

        for (int len = 2; len <= n; ++len) {
            int cnt = n - len + 1;
            for (int i = 0; i < cnt; ++i) {
                int j = i + len - 1;
                if (s[i] == s[j]) {
                    c[i] = a[i + 1] + 2;
                } else {
                    c[i] = b[i] > b[i + 1] ? b[i] : b[i + 1];
                }
            }

            int *tmp = a;
            a = b;
            b = c;
            c = tmp;
        }

        int lps = b[0];
        cout << n - lps << '\n';
    }

    return 0;
}
