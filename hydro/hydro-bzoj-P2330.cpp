#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<vector<Edge>> g(N + 1);
    vector<vector<Edge>> rg(N + 1);

    auto add_edge = [&](int u, int v, int w) {
        g[u].push_back({v, w});
        rg[v].push_back({u, w});
    };

    for (int i = 0; i < K; ++i) {
        int X, A, B;
        cin >> X >> A >> B;
        if (X == 1) {
            add_edge(A, B, 0);
            add_edge(B, A, 0);
        } else if (X == 2) {
            add_edge(A, B, 1);
        } else if (X == 3) {
            add_edge(B, A, 0);
        } else if (X == 4) {
            add_edge(B, A, 1);
        } else if (X == 5) {
            add_edge(A, B, 0);
        }
    }

    // super source 0 -> i weight 1
    for (int i = 1; i <= N; ++i) {
        add_edge(0, i, 1);
    }

    int V = N + 1;

    // Tarjan SCC iterative
    vector<int> dfn(V, -1), low(V, -1), scc_id(V, -1);
    vector<char> in_stack(V, false);
    stack<int> st;
    int timer = 0, scc_cnt = 0;

    for (int start = 0; start < V; ++start) {
        if (dfn[start] != -1) continue;
        struct Frame {
            int u;
            int idx;
        };
        stack<Frame> dfs;
        dfs.push({start, 0});
        dfn[start] = low[start] = timer++;
        st.push(start);
        in_stack[start] = true;

        while (!dfs.empty()) {
            Frame &f = dfs.top();
            int u = f.u;
            if (f.idx < (int)g[u].size()) {
                int v = g[u][f.idx].to;
                ++f.idx;
                if (dfn[v] == -1) {
                    dfn[v] = low[v] = timer++;
                    st.push(v);
                    in_stack[v] = true;
                    dfs.push({v, 0});
                } else if (in_stack[v]) {
                    low[u] = min(low[u], dfn[v]);
                }
            } else {
                dfs.pop();
                if (!dfs.empty()) {
                    int parent = dfs.top().u;
                    low[parent] = min(low[parent], low[u]);
                }
                if (low[u] == dfn[u]) {
                    while (true) {
                        int v = st.top();
                        st.pop();
                        in_stack[v] = false;
                        scc_id[v] = scc_cnt;
                        if (v == u) break;
                    }
                    ++scc_cnt;
                }
            }
        }
    }

    // check positive weight edge inside same SCC
    for (int u = 0; u < V; ++u) {
        for (auto &e : g[u]) {
            if (scc_id[u] == scc_id[e.to] && e.w > 0) {
                cout << -1 << '\n';
                return 0;
            }
        }
    }

    // build condensation DAG with edge weights
    vector<vector<pair<int,int>>> dag(scc_cnt);
    vector<int> indeg(scc_cnt, 0);
    for (int u = 0; u < V; ++u) {
        for (auto &e : g[u]) {
            int su = scc_id[u], sv = scc_id[e.to];
            if (su != sv) {
                dag[su].push_back({sv, e.w});
                indeg[sv]++;
            }
        }
    }

    // topological order
    vector<int> topo;
    queue<int> q;
    for (int i = 0; i < scc_cnt; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (auto &pr : dag[u]) {
            int v = pr.first;
            if (--indeg[v] == 0) q.push(v);
        }
    }

    // longest path on DAG from source SCC (scc_id[0])
    const long long NEG = -1e18;
    vector<long long> dist(scc_cnt, NEG);
    int src = scc_id[0];
    dist[src] = 0;

    for (int u : topo) {
        if (dist[u] == NEG) continue;
        for (auto &pr : dag[u]) {
            int v = pr.first; long long w = pr.second;
            if (dist[v] < dist[u] + w) dist[v] = dist[u] + w;
        }
    }

    long long ans = 0;
    for (int i = 1; i <= N; ++i) {
        int s = scc_id[i];
        if (dist[s] == NEG) {
            cout << -1 << '\n';
            return 0;
        }
        ans += dist[s];
    }

    cout << ans << '\n';
    return 0;
}
