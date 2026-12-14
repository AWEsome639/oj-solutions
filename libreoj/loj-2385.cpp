#include <bits/stdc++.h>
using namespace std;

const long long NEG = -1e18;

int N, K, M;
vector<long long> S, T;

int main() {
    scanf("%d %d", &N, &K);
    vector<pair<long long,long long>> raw(N);
    for (int i = 0; i < N; i++) scanf("%lld %lld", &raw[i].first, &raw[i].second);
    sort(raw.begin(), raw.end(), [](const pair<long long,long long>&a, const pair<long long,long long>&b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });
    long long maxT = -1;
    for (auto &pr : raw) {
        if (pr.second > maxT) {
            S.push_back(pr.first);
            T.push_back(pr.second);
            maxT = pr.second;
        }
    }
    M = (int)S.size();
    S.insert(S.begin(), 0); T.insert(T.begin(), 0);

    vector<vector<long long>> dp(M + 1, vector<long long>(K + 1, NEG));
    vector<vector<long long>> pref(M + 1, vector<long long>(K + 1, NEG));

    int q = 1;
    for (int n = 1; n <= M; n++) {
        while (q <= n && T[q] <= S[n]) q++;
        long long len = T[n] - S[n];
        for (int j = 0; j <= K; j++) {
            long long best = NEG;
            if (j <= n - 1) best = max(best, len);
            // case 2: keep no interval intersecting n
            int rem2 = n - q;
            int j2 = max(0, j - rem2);
            long long pv = (q - 1 >= 1) ? pref[q - 1][j2] : (j2 == 0 ? 0 : NEG);
            if (pv != NEG) best = max(best, pv + len);
            // case 3: keep leftmost intersecting interval q
            if (q < n) {
                int rem3 = n - q - 1;
                int j3 = max(0, j - rem3);
                if (dp[q][j3] != NEG) {
                    long long add = T[n] - max(S[n], T[q]);
                    best = max(best, dp[q][j3] + add);
                }
            }
            dp[n][j] = best;
        }
        for (int j = 0; j <= K; j++) pref[n][j] = max(pref[n - 1][j], dp[n][j]);
    }

    int firedFiltered = N - M;
    long long ans = 0;
    for (int n = 1; n <= M; n++) {
        int need = K - firedFiltered - (M - n);
        if (need < 0) need = 0;
        if (need <= K && dp[n][need] != NEG) ans = max(ans, dp[n][need]);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(NK), Memory: O(NK)
