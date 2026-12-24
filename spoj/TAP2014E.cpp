#include <bits/stdc++.h>
using namespace std;
int main() {
    int A, N;
    while (scanf("%d %d", &A, &N) == 2) {
        vector<vector<int>> authors(A);
        vector<vector<int>> personArts(N + 1);
        for (int i = 0; i < A; ++i) {
            int C;
            scanf("%d", &C);
            authors[i].resize(C);
            for (int j = 0; j < C; ++j) {
                int p;
                scanf("%d", &p);
                authors[i][j] = p;
                personArts[p].push_back(i);
            }
        }
        vector<int> dist(N + 1, -1);
        vector<char> artSeen(A, 0);
        queue<int> q;
        dist[1] = 0;
        q.push(1);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            int d = dist[u];
            for (int art : personArts[u]) {
                if (artSeen[art]) continue;
                artSeen[art] = 1;
                for (int v : authors[art]) {
                    if (dist[v] == -1) {
                        dist[v] = d + 1;
                        q.push(v);
                    }
                }
            }
        }
        int D = 0, M = 0;
        long long S = 0;
        for (int i = 1; i <= N; ++i) {
            if (dist[i] >= 0) {
                ++D;
                if (dist[i] > M) M = dist[i];
                S += dist[i];
            }
        }
        printf("%d %d %lld\n", D, M, S);
    }
    return 0;
}
