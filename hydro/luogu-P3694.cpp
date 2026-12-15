#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<int> a(N);
    vector<int> c(M, 0);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
        --a[i];
        ++c[a[i]];
    }

    // pref[i * M + j] = number of idols from band j in a[0..i-1]
    vector<int> pref((size_t)(N + 1) * M, 0);
    for (int i = 0; i < N; ++i) {
        int* cur = &pref[(size_t)i * M];
        int* nxt = &pref[(size_t)(i + 1) * M];
        for (int j = 0; j < M; ++j) nxt[j] = cur[j];
        ++nxt[a[i]];
    }

    // gain[p * M + j] = number of band j idols in a[p..p+c[j]-1]
    vector<int> gain((size_t)(N + 1) * M, 0);
    for (int p = 0; p <= N; ++p) {
        int* row = &gain[(size_t)p * M];
        const int* base = &pref[(size_t)p * M];
        for (int j = 0; j < M; ++j) {
            int r = p + c[j];
            if (r <= N) {
                row[j] = pref[(size_t)r * M + j] - base[j];
            }
        }
    }

    int totalMasks = 1 << M;
    vector<int> cnt(totalMasks, 0);
    for (int mask = 1; mask < totalMasks; ++mask) {
        int lb = mask & -mask;
        int j = 0;
        while ((1 << j) != lb) ++j;
        cnt[mask] = cnt[mask ^ lb] + c[j];
    }

    // dp[mask] = maximum number of idols that can stay when the bands
    // in mask occupy the first cnt[mask] positions.
    vector<int> dp(totalMasks, -1);
    dp[0] = 0;
    for (int mask = 0; mask < totalMasks; ++mask) {
        if (dp[mask] < 0) continue;
        int pos = cnt[mask];
        const int* g = &gain[(size_t)pos * M];
        int rest = (totalMasks - 1) ^ mask;
        while (rest) {
            int lb = rest & -rest;
            int j = 0;
            while ((1 << j) != lb) ++j;
            int nm = mask | lb;
            int val = dp[mask] + g[j];
            if (val > dp[nm]) dp[nm] = val;
            rest ^= lb;
        }
    }

    cout << N - dp[totalMasks - 1] << '\n';
    return 0;
}
