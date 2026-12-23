#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    while (getline(cin, S)) {
        if (!S.empty() && S.back() == '\r') S.pop_back();
        if (!S.empty() && S[0] == '#') break;
        if (!getline(cin, T)) break;
        if (!T.empty() && T.back() == '\r') T.pop_back();
        int n = (int)S.size(), m = (int)T.size();
        vector<int> prev(m + 1, 0), cur(m + 1, 0);
        for (int i = 1; i <= n; ++i) {
            cur[0] = 0;
            for (int j = 1; j <= m; ++j) {
                if (S[i - 1] == T[j - 1]) cur[j] = prev[j - 1] + 1;
                else cur[j] = max(prev[j], cur[j - 1]);
            }
            swap(prev, cur);
        }
        long long lcs = prev[m];
        long long ans = 15LL * n + 30LL * m - 45LL * lcs;
        cout << ans << '\n';
    }
    return 0;
}
