#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L;
    cin >> L;
    string s;
    for (int tc = 1; tc <= L; ++tc) {
        cin >> s;
        int n = (int)s.size();
        vector<vector<bool>> dpSet(n, vector<bool>(n, false));
        vector<vector<bool>> dpElem(n, vector<bool>(n, false));
        vector<vector<bool>> dpList(n, vector<bool>(n, false));

        for (int len = 1; len <= n; ++len) {
            for (int l = 0; l + len - 1 < n; ++l) {
                int r = l + len - 1;
                // dpSet
                if (len >= 2 && s[l] == '{' && s[r] == '}') {
                    if (len == 2) {
                        dpSet[l][r] = true;
                    } else {
                        dpSet[l][r] = dpList[l + 1][r - 1];
                    }
                }
                // dpElem
                if (dpSet[l][r]) {
                    dpElem[l][r] = true;
                } else if (len == 1 && (s[l] == '{' || s[l] == '}' || s[l] == ',')) {
                    dpElem[l][r] = true;
                }
                // dpList
                if (dpElem[l][r]) {
                    dpList[l][r] = true;
                } else {
                    for (int k = l + 1; k <= r - 1; ++k) {
                        if (s[k] == ',' && dpElem[l][k - 1] && dpList[k + 1][r]) {
                            dpList[l][r] = true;
                            break;
                        }
                    }
                }
            }
        }

        bool ans = (n >= 2 && dpSet[0][n - 1]);
        cout << "Word #" << tc << ": " << (ans ? "Set" : "No Set") << "\n";
    }

    return 0;
}
