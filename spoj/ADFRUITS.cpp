#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    string out;
    while (cin >> a >> b) {
        int n = (int)a.size(), m = (int)b.size();
        vector<vector<int> > dp(n + 1, vector<int>(m + 1, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--) {
                if (a[i] == b[j]) dp[i][j] = 1 + dp[i + 1][j + 1];
                else dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
            }
        string res;
        int i = 0, j = 0;
        while (i < n && j < m) {
            if (a[i] == b[j]) { res.push_back(a[i]); i++; j++; }
            else if (dp[i + 1][j] >= dp[i][j + 1]) { res.push_back(a[i]); i++; }
            else { res.push_back(b[j]); j++; }
        }
        while (i < n) { res.push_back(a[i]); i++; }
        while (j < m) { res.push_back(b[j]); j++; }
        out += res;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
