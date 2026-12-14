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

    vector<vector<pair<ll,int>>> bestA(n + 1), bestD(n + 1);
    for (int B = 2; B <= n; B++) {
        for (int x = 2; x <= n; x++) {
            if (reach[1][x] && reach[x][B]) bestA[B].push_back({score[x], x});
        }
        sort(bestA[B].rbegin(), bestA[B].rend());
        if (bestA[B].size() > 3) bestA[B].resize(3);
    }
    for (int C = 2; C <= n; C++) {
        for (int x = 2; x <= n; x++) {
            if (reach[C][x] && reach[x][1]) bestD[C].push_back({score[x], x});
        }
        sort(bestD[C].rbegin(), bestD[C].rend());
        if (bestD[C].size() > 4) bestD[C].resize(4);
    }

    ll ans = 0;
    for (int B = 2; B <= n; B++) {
        for (int C = 2; C <= n; C++) {
            if (B == C || !reach[B][C]) continue;
            int A = -1;
            for (auto &p : bestA[B]) {
                int x = p.second;
                if (x != B && x != C) { A = x; break; }
            }
            if (A < 0) continue;
            int D = -1;
            for (auto &p : bestD[C]) {
                int x = p.second;
                if (x != B && x != C && x != A) { D = x; break; }
            }
            if (D < 0) continue;
            ans = max(ans, score[A] + score[B] + score[C] + score[D]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n(n+m)+n^2), Memory: O(n^2)
