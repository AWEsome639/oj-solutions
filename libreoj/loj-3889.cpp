#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, m, k;
vector<vector<int>> adj;
vector<ll> score;
vector<vector<char>> reach;

void bfs(int s) {
    vector<int> dist(n + 1, -1);
    queue<int> q;
    dist[s] = 0; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dist[u] >= k + 1) continue;
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    for (int v = 1; v <= n; v++) reach[s][v] = (dist[v] != -1 && dist[v] <= k + 1);
}

int main() {
    freopen("holiday.in", "r", stdin);
    freopen("holiday.out", "w", stdout);
    scanf("%d %d %d", &n, &m, &k);
    score.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) scanf("%lld", &score[i]);
    adj.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    reach.assign(n + 1, vector<char>(n + 1, 0));
    for (int s = 1; s <= n; s++) bfs(s);

    // bestA[B]: top 3 candidates x (x != 1, reachable 1->x and x->B), by score.
    // bestD[C]: top 4 candidates x (x != 1, reachable C->x and x->1), by score.
    // At most 2 / 3 of them can be forbidden (B,C / B,C,A), so the lists suffice.
    vector<array<pair<ll,int>, 3> > bestA(n + 1);
    vector<int> cntA(n + 1, 0);
    vector<array<pair<ll,int>, 4> > bestD(n + 1);
    vector<int> cntD(n + 1, 0);

    for (int B = 2; B <= n; B++) {
        for (int x = 2; x <= n; x++) {
            if (reach[1][x] && reach[x][B]) {
                pair<ll,int> cur(score[x], x);
                int c = cntA[B];
                if (c < 3) {
                    bestA[B][c] = cur;
                    cntA[B] = c + 1;
                    int j = c;
                    while (j > 0 && bestA[B][j - 1].first < bestA[B][j].first) {
                        swap(bestA[B][j - 1], bestA[B][j]); j--;
                    }
                } else if (cur.first > bestA[B][2].first) {
                    bestA[B][2] = cur;
                    int j = 2;
                    while (j > 0 && bestA[B][j - 1].first < bestA[B][j].first) {
                        swap(bestA[B][j - 1], bestA[B][j]); j--;
                    }
                }
            }
        }
    }
    for (int C = 2; C <= n; C++) {
        for (int x = 2; x <= n; x++) {
            if (reach[C][x] && reach[x][1]) {
                pair<ll,int> cur(score[x], x);
                int c = cntD[C];
                if (c < 4) {
                    bestD[C][c] = cur;
                    cntD[C] = c + 1;
                    int j = c;
                    while (j > 0 && bestD[C][j - 1].first < bestD[C][j].first) {
                        swap(bestD[C][j - 1], bestD[C][j]); j--;
                    }
                } else if (cur.first > bestD[C][3].first) {
                    bestD[C][3] = cur;
                    int j = 3;
                    while (j > 0 && bestD[C][j - 1].first < bestD[C][j].first) {
                        swap(bestD[C][j - 1], bestD[C][j]); j--;
                    }
                }
            }
        }
    }

    ll ans = 0;
    for (int B = 2; B <= n; B++) {
        for (int C = 2; C <= n; C++) {
            if (B == C || !reach[B][C]) continue;
            int A = -1;
            for (int i = 0; i < cntA[B]; i++) {
                int x = bestA[B][i].second;
                if (x != B && x != C) { A = x; break; }
            }
            if (A < 0) continue;
            int D = -1;
            for (int i = 0; i < cntD[C]; i++) {
                int x = bestD[C][i].second;
                if (x != B && x != C && x != A) { D = x; break; }
            }
            if (D < 0) continue;
            ll val = score[A] + score[B] + score[C] + score[D];
            if (val > ans) ans = val;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n(n+m)+n^2), Memory: O(n^2)
