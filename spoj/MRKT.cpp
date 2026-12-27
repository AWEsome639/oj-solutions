#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<string> s(n);
        for (int i = 0; i < n; ++i) {
            cin >> s[i];
        }

        string ans;
        int len = s[0].size();
        for (int i = 0; i < len; ++i) {
            char c = s[0][i];
            bool ok = true;
            for (int j = 1; j < n; ++j) {
                if (s[j][i] != c) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                ans.push_back(c);
            } else {
                break;
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
