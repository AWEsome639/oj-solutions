#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int K, L;
        scanf("%d %d", &K, &L);
        static char keys[200], letters[200];
        scanf("%s %s", keys, letters);
        vector<ll> F(L + 1, 0);
        for (int i = 1; i <= L; i++) scanf("%lld", &F[i]);
        vector<ll> pre(L + 1, 0), preIF(L + 1, 0);
        for (int i = 1; i <= L; i++) {
            pre[i] = pre[i - 1] + F[i];
            preIF[i] = preIF[i - 1] + F[i] * i;
        }
        auto cost = [&](int a, int b) -> ll {
            ll sumIF = preIF[b] - preIF[a - 1];
            ll sumF = pre[b] - pre[a - 1];
            return sumIF - (ll)(a - 1) * sumF;
        };
        vector<vector<ll>> dp(K + 1, vector<ll>(L + 1, INF));
        vector<vector<int>> cut(K + 1, vector<int>(L + 1, -1));
        dp[0][0] = 0;
        for (int k = 1; k <= K; k++) {
            for (int i = k; i <= L; i++) {
                for (int j = k - 1; j <= i - 1; j++) {
                    if (dp[k - 1][j] >= INF) continue;
                    ll cand = dp[k - 1][j] + cost(j + 1, i);
                    if (cand < dp[k][i]) {
                        dp[k][i] = cand;
                        cut[k][i] = j;
                    }
                }
            }
        }
        vector<pair<int, int>> groups(K);
        int cur = L;
        for (int k = K; k >= 1; k--) {
            int j = cut[k][cur];
            groups[k - 1] = make_pair(j + 1, cur);
            cur = j;
        }
        printf("Keypad #%d:\n", tc);
        for (int k = 0; k < K; k++) {
            printf("%c: ", keys[k]);
            for (int i = groups[k].first; i <= groups[k].second; i++) printf("%c", letters[i - 1]);
            printf("\n");
        }
        printf("\n");
    }
    return 0;
}
