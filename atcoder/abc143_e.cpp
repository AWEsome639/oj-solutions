#include <bits/stdc++.h>
using namespace std;
static const long long INF = (long long)4e18;
int main() {
    int N, M;
    long long L;
    if (scanf("%d %d %lld", &N, &M, &L) != 3) return 1;
    vector<vector<long long> > d(N, vector<long long>(N, INF));
    for (int i = 0; i < N; i++) d[i][i] = 0;
    for (int i = 0; i < M; i++) {
        int a, b;
        long long c;
        scanf("%d %d %lld", &a, &b, &c);
        a--; b--;
        if (c < d[a][b]) { d[a][b] = c; d[b][a] = c; }
    }
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) {
            if (d[i][k] >= INF) continue;
            for (int j = 0; j < N; j++) {
                if (d[k][j] >= INF) continue;
                long long v = d[i][k] + d[k][j];
                if (v < d[i][j]) d[i][j] = v;
            }
        }
    vector<vector<int> > e(N, vector<int>(N, 1 << 29));
    for (int i = 0; i < N; i++) e[i][i] = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (i != j && d[i][j] <= L) e[i][j] = 1;
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) {
            if (e[i][k] >= (1 << 29)) continue;
            for (int j = 0; j < N; j++) {
                if (e[k][j] >= (1 << 29)) continue;
                if (e[i][k] + e[k][j] < e[i][j]) e[i][j] = e[i][k] + e[k][j];
            }
        }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int s, t;
        scanf("%d %d", &s, &t);
        s--; t--;
        if (e[s][t] >= (1 << 29)) printf("-1\n");
        else printf("%d\n", e[s][t] - 1);
    }
    return 0;
}
