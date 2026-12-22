#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        string s; cin >> s;
        int n = s.size();
        int l = -1, r = -1;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '1') {
                if (l == -1) l = i;
                r = i;
            }
        }
        int ans = 0;
        if (l != -1) {
            for (int i = l + 1; i < r; ++i) {
                if (s[i] == '0') ++ans;
            }
        }
        cout << ans << '\n';
    }
}