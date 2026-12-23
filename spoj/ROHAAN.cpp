#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        vector<vector<long long>> d(N, vector<long long>(N));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                scanf("%lld", &d[i][j]);
        for (int k = 0; k < N; ++k)
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        int R;
        scanf("%d", &R);
        long long total = 0;
        for (int i = 0; i < R; ++i) {
            int s, t;
            scanf("%d %d", &s, &t);
            total += d[s - 1][t - 1];
        }
        printf("Case #%d: %lld\n", tc, total);
    }
    return 0;
}
