#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    string S;
    if (!(cin >> N >> K >> S)) return 0;
    int states = 1 << (K - 1);
    int keepMask = states - 1;
    vector<int> dp(states, 0), ndp(states, 0);
    dp[0] = 1;
    for (int pos = 0; pos < N; ++pos) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int mask = 0; mask < states; ++mask) {
            if (dp[mask] == 0) continue;
            for (int c = 0; c < 2; ++c) {
                char ch = c ? 'B' : 'A';
                if (S[pos] != '?' && S[pos] != ch) continue;
                int window = (mask << 1) | c;  // last K chars once pos+1 >= K
                if (pos + 1 >= K) {
                    bool pal = true;
                    for (int j = 0; j < K / 2; ++j) {
                        if (((window >> j) & 1) != ((window >> (K - 1 - j)) & 1)) {
                            pal = false;
                            break;
                        }
                    }
                    if (pal) continue;
                }
                int nmask = window & keepMask;
                int nv = ndp[nmask] + dp[mask];
                if (nv >= MOD) nv -= MOD;
                ndp[nmask] = nv;
            }
        }
        dp.swap(ndp);
    }
    int ans = 0;
    for (int v : dp) {
        ans += v;
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
    return 0;
}
