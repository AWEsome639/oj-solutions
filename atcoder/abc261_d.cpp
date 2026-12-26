#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<long long> X(N + 1);
    for (int i = 1; i <= N; i++) {
        scanf("%lld", &X[i]);
    }
    vector<long long> bonus(N + 1, 0);
    for (int i = 0; i < M; i++) {
        int c;
        long long y;
        scanf("%d %lld", &c, &y);
        bonus[c] = y;
    }

    // dp[i][j] = max money after i tosses with counter = j
    // Use rolling array to save memory
    vector<long long> prev(N + 1, -1), cur(N + 1, -1);
    prev[0] = 0;

    for (int i = 1; i <= N; i++) {
        fill(cur.begin(), cur.end(), -1);
        // Option 1: tails -> counter becomes 0
        long long best = -1;
        for (int j = 0; j <= N; j++) {
            if (prev[j] > best) best = prev[j];
        }
        cur[0] = best;

        // Option 2: heads -> counter becomes j (from j-1)
        for (int j = 1; j <= i; j++) {
            if (prev[j - 1] != -1) {
                cur[j] = prev[j - 1] + X[i] + bonus[j];
            }
        }

        swap(prev, cur);
    }

    long long ans = 0;
    for (int j = 0; j <= N; j++) {
        if (prev[j] > ans) ans = prev[j];
    }
    printf("%lld\n", ans);
    return 0;
}
