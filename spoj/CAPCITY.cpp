#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int> > adj(N + 1), radj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        radj[b].push_back(a);
    }
    vector<char> vis(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<pair<int, int> > st;
    for (int s = 1; s <= N; s++) {
        if (vis[s]) continue;
        vis[s] = 1;
        st.clear();
        st.push_back(make_pair(s, 0));
        while (!st.empty()) {
            int u = st.back().first;
            int& idx = st.back().second;
            if (idx < (int)adj[u].size()) {
                int v = adj[u][idx++];
                if (!vis[v]) { vis[v] = 1; st.push_back(make_pair(v, 0)); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    vector<int> comp(N + 1, -1);
    int compCnt = 0;
    vector<int> st2;
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        if (comp[u] != -1) continue;
        comp[u] = compCnt;
        st2.clear();
        st2.push_back(u);
        while (!st2.empty()) {
            int x = st2.back();
            st2.pop_back();
            for (size_t k = 0; k < radj[x].size(); k++) {
                int v = radj[x][k];
                if (comp[v] == -1) { comp[v] = compCnt; st2.push_back(v); }
            }
        }
        compCnt++;
    }
    vector<char> outdeg(compCnt, 0);
    for (int u = 1; u <= N; u++)
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (comp[u] != comp[v]) outdeg[comp[u]] = 1;
        }
    int sink = -1, sinks = 0;
    for (int c = 0; c < compCnt; c++) {
        if (!outdeg[c]) { sink = c; sinks++; }
    }
    string out;
    if (sinks != 1) {
        out = "0\n";
    } else {
        vector<int> cities;
        for (int i = 1; i <= N; i++) if (comp[i] == sink) cities.push_back(i);
        out += to_string(cities.size());
        out.push_back('\n');
        for (size_t i = 0; i < cities.size(); i++) {
            if (i) out.push_back(' ');
            out += to_string(cities[i]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
