#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, E;
    if (!(cin >> N >> E)) return 0;
    vector<vector<int> > adj(N + 1);
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> tin(N + 1, 0), tout(N + 1, 0), low(N + 1, 0), parent(N + 1, 0);
    vector<vector<int> > children(N + 1);
    int timer = 0;
    // iterative DFS from root 1; graph is connected
    vector<pair<int,int> > st; // (vertex, next adjacency index)
    tin[1] = low[1] = ++timer;
    st.push_back(make_pair(1, 0));
    while (!st.empty()) {
        int v = st.back().first;
        int &idx = st.back().second;
        if (idx < (int)adj[v].size()) {
            int to = adj[v][idx++];
            if (to == parent[v]) continue;
            if (tin[to] == 0) {
                parent[to] = v;
                children[v].push_back(to);
                tin[to] = low[to] = ++timer;
                st.push_back(make_pair(to, 0));
            } else {
                if (tin[to] < low[v]) low[v] = tin[to];
            }
        } else {
            tout[v] = timer;
            st.pop_back();
            if (parent[v]) {
                if (low[v] < low[parent[v]]) low[parent[v]] = low[v];
            }
        }
    }
    auto isAncestor = [&](int u, int v) -> bool {
        // is u ancestor of v (u may equal v)
        return tin[u] <= tin[v] && tin[v] <= tout[u];
    };
    auto findChild = [&](int c, int x) -> int {
        // given x in subtree(c), x != c, return direct child of c whose subtree contains x
        const vector<int>& ch = children[c];
        int lo = 0, hi = (int)ch.size() - 1, res = -1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (tin[ch[mid]] <= tin[x]) { res = ch[mid]; lo = mid + 1; }
            else hi = mid - 1;
        }
        return res;
    };
    int Q;
    cin >> Q;
    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int A, B, G1, G2;
            cin >> A >> B >> G1 >> G2;
            int child = -1;
            if (parent[G1] == G2) child = G1;
            else if (parent[G2] == G1) child = G2;
            bool isBridge = false;
            if (child != -1) {
                int p = parent[child];
                if (low[child] > tin[p]) isBridge = true;
            }
            if (!isBridge) {
                cout << "da\n";
            } else {
                bool inA = isAncestor(child, A);
                bool inB = isAncestor(child, B);
                cout << (inA == inB ? "da\n" : "ne\n");
            }
        } else {
            int A, B, C;
            cin >> A >> B >> C;
            int compA, compB;
            if (parent[C] == 0) {
                if ((int)children[C].size() <= 1) {
                    cout << "da\n";
                    continue;
                }
                compA = findChild(C, A);
                compB = findChild(C, B);
            } else {
                if (!isAncestor(C, A)) compA = 0;
                else {
                    int ch = findChild(C, A);
                    compA = (low[ch] >= tin[C]) ? ch : 0;
                }
                if (!isAncestor(C, B)) compB = 0;
                else {
                    int ch = findChild(C, B);
                    compB = (low[ch] >= tin[C]) ? ch : 0;
                }
            }
            cout << (compA == compB ? "da\n" : "ne\n");
        }
    }
    return 0;
}
