#include <bits/stdc++.h>
using namespace std;
static inline int letter_index(char c) {
    if ('A' <= c && c <= 'Z') return c - 'A';
    return c - 'a' + 26;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int U, L, P;
    if (!(cin >> U >> L >> P)) return 0;
    bool valid[52][52] = {};
    for (int i = 0; i < P; ++i) {
        string s;
        cin >> s;
        valid[letter_index(s[0])][letter_index(s[1])] = true;
    }
    vector<vector<int>> out(52);
    for (int a = 0; a < 52; ++a)
        for (int b = 0; b < 52; ++b)
            if (valid[a][b]) out[a].push_back(b);
    const int MOD = 97654321;
    const int W = L + 1;
    const int STATES = (U + 1) * W * 52;
    vector<int> dp(STATES, 0);
    auto idx = [&](int u, int l, int c) { return (u * W + l) * 52 + c; };
    for (int c = 0; c < 26; ++c) if (U >= 1) dp[idx(1, 0, c)] = 1;
    for (int c = 26; c < 52; ++c) if (L >= 1) dp[idx(0, 1, c)] = 1;
    for (int total = 1; total < U + L; ++total) {
        int uLo = max(0, total - L), uHi = min(U, total);
        for (int u = uLo; u <= uHi; ++u) {
            int l = total - u;
            for (int last = 0; last < 52; ++last) {
                int val = dp[idx(u, l, last)];
                if (!val || out[last].empty()) continue;
                for (int nxt : out[last]) {
                    int nu = u + (nxt < 26 ? 1 : 0);
                    int nl = l + (nxt >= 26 ? 1 : 0);
                    if (nu > U || nl > L) continue;
                    int &ref = dp[idx(nu, nl, nxt)];
                    ref += val;
                    if (ref >= MOD) ref -= MOD;
                }
            }
        }
    }
    int ans = 0;
    for (int c = 0; c < 52; ++c) {
        ans += dp[idx(U, L, c)];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
    return 0;
}
