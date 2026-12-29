#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    int m, K;
    if (!(cin >> n >> m >> K)) return 0;
    string pat;
    cin >> pat;
    if (K == 1) { cout << 0 << "\n"; return 0; }
    vector<int> pi(m, 0);
    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pat[i] != pat[j]) j = pi[j - 1];
        if (pat[i] == pat[j]) j++;
        pi[i] = j;
    }
    vector<vector<ll>> trans(m, vector<ll>(m, 0));
    for (int state = 0; state < m; state++) {
        for (int d = 0; d <= 9; d++) {
            char c = char('0' + d);
            int k = state;
            while (k > 0 && pat[k] != c) k = pi[k - 1];
            if (pat[k] == c) k++;
            if (k == m) continue; // forbidden pattern appeared
            trans[state][k] = (trans[state][k] + 1) % K;
        }
    }
    auto mul = [&](const vector<vector<ll>>& A, const vector<vector<ll>>& B) {
        vector<vector<ll>> C(m, vector<ll>(m, 0));
        for (int i = 0; i < m; i++)
            for (int k = 0; k < m; k++) if (A[i][k])
                for (int j = 0; j < m; j++) if (B[k][j])
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % K;
        return C;
    };
    vector<vector<ll>> res(m, vector<ll>(m, 0));
    for (int i = 0; i < m; i++) res[i][i] = 1 % K;
    vector<vector<ll>> base = trans;
    while (n > 0) {
        if (n & 1LL) res = mul(res, base);
        base = mul(base, base);
        n >>= 1;
    }
    ll ans = 0;
    for (int j = 0; j < m; j++) ans = (ans + res[0][j]) % K;
    cout << ans << "\n";
    return 0;
}
