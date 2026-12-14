#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<int> val;
vector<int> comp;
vector<int> ch;
vector<char> peak;
vector<vector<int>> adj;

int find(vector<int> &par, int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    scanf("%d %d", &N, &M);
    int tot = N * M;
    val.resize(tot);
    comp.assign(tot, -1);
    for (int i = 0; i < tot; i++) scanf("%d", &val[i]);

    int C = 0;
    int dx[8] = {-1,-1,-1,0,0,1,1,1};
    int dy[8] = {-1,0,1,-1,1,-1,0,1};
    for (int s = 0; s < tot; s++) {
        if (comp[s] != -1) continue;
        queue<int> q;
        q.push(s);
        comp[s] = C;
        while (!q.empty()) {
            int id = q.front(); q.pop();
            int x = id / M, y = id % M;
            for (int d = 0; d < 8; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
                int nid = nx * M + ny;
                if (comp[nid] == -1 && val[nid] == val[id]) {
                    comp[nid] = C;
                    q.push(nid);
                }
            }
        }
        C++;
    }

    ch.resize(C);
    for (int i = 0; i < tot; i++) ch[comp[i]] = val[i];

    vector<pair<int,int>> edges;
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < M; y++) {
            int id = x * M + y;
            for (int d = 0; d < 8; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
                int nid = nx * M + ny;
                if (comp[id] != comp[nid]) {
                    int u = comp[id], v = comp[nid];
                    if (u < v) edges.push_back({u, v});
                    else edges.push_back({v, u});
                }
            }
        }
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());

    adj.assign(C, {});
    vector<char> higher(C, 0);
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        adj[u].push_back(v);
        adj[v].push_back(u);
        if (ch[u] > ch[v]) higher[v] = 1;
        else if (ch[v] > ch[u]) higher[u] = 1;
    }

    peak.assign(C, 0);
    vector<int> peaks;
    for (int i = 0; i < C; i++) {
        if (!higher[i]) { peak[i] = 1; peaks.push_back(i); }
    }

    vector<int> order(C);
    for (int i = 0; i < C; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) {
        return ch[a] > ch[b];
    });

    vector<int> par(C, -1);
    vector<int> maxPeak(C, -1);
    vector<vector<int>> plist(C);
    vector<char> active(C, 0);
    vector<long long> ans(C, 0);

    int i = 0;
    while (i < C) {
        int H = ch[order[i]];
        int j = i;
        while (j < C && ch[order[j]] == H) j++;
        for (int t = i; t < j; t++) {
            int c = order[t];
            par[c] = c;
            maxPeak[c] = peak[c] ? ch[c] : -1;
            if (peak[c]) plist[c].push_back(c);
            active[c] = 1;
        }
        for (int t = i; t < j; t++) {
            int c = order[t];
            for (int nb : adj[c]) {
                if (!active[nb]) continue;
                int ra = find(par, c), rb = find(par, nb);
                if (ra == rb) continue;
                if (maxPeak[ra] < maxPeak[rb]) swap(ra, rb);
                if (maxPeak[ra] > maxPeak[rb]) {
                    for (int p : plist[rb]) ans[p] = H;
                    plist[rb].clear();
                }
                if (plist[ra].size() < plist[rb].size()) swap(plist[ra], plist[rb]);
                for (int p : plist[rb]) plist[ra].push_back(p);
                maxPeak[ra] = max(maxPeak[ra], maxPeak[rb]);
                par[rb] = ra;
            }
        }
        i = j;
    }

    sort(peaks.begin(), peaks.end(), [&](int a, int b) {
        if (ch[a] != ch[b]) return ch[a] > ch[b];
        return ans[a] > ans[b];
    });

    printf("%d\n", (int)peaks.size());
    for (int p : peaks) printf("%d %lld\n", ch[p], ans[p]);
    return 0;
}
// Time: O(NM log(NM)), Memory: O(NM)
