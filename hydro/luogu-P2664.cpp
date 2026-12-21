#include <bits/stdc++.h>
using namespace std;

struct Event {
    int u, p, state;
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> color(n + 1);
    int maxC = 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &color[i]);
        if (color[i] > maxC) maxC = color[i];
    }

    vector<vector<int> > adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> parent(n + 1, 0);
    vector<int> pSame(n + 1, 0);
    vector<int> bSame(n + 1, 0);
    vector<int> oldBranch(n + 1, 0);
    vector<int> last(maxC + 1, 0);
    vector<int> branch(maxC + 1, 0);
    vector<int> order;
    order.reserve(n);

    // First DFS: root the tree and find the nearest same-color ancestor.
    vector<Event> st;
    st.reserve(2 * n + 5);
    st.push_back(Event{1, 0, 0});
    while (!st.empty()) {
        Event ev = st.back();
        st.pop_back();
        int u = ev.u;
        int p = ev.p;

        if (ev.state == 0) {
            int c = color[u];
            oldBranch[u] = branch[c];
            if (p != 0) branch[color[p]] = u;

            int prev = last[c];
            pSame[u] = prev;
            if (prev != 0) bSame[u] = branch[c];
            last[c] = u;

            parent[u] = p;
            order.push_back(u);

            st.push_back(Event{u, p, 1});
            for (int i = (int)adj[u].size() - 1; i >= 0; --i) {
                int v = adj[u][i];
                if (v != p) st.push_back(Event{v, u, 0});
            }
        } else {
            int c = color[u];
            last[c] = pSame[u];
            branch[c] = oldBranch[u];
        }
    }

    vector<int> sz(n + 1, 1);
    for (int i = n - 1; i > 0; --i) {
        int u = order[i];
        sz[parent[u]] += sz[u];
    }

    vector<int> removed(n + 1, 0);
    vector<long long> rootsum(maxC + 1, 0);
    long long base = 0;

    for (int u = 1; u <= n; ++u) {
        if (pSame[u] != 0) {
            removed[bSame[u]] += sz[u];
        } else {
            rootsum[color[u]] += sz[u];
            base += sz[u];
        }
    }

    vector<long long> h(maxC + 1, 0);
    for (int c = 1; c <= maxC; ++c) {
        h[c] = (long long)n - rootsum[c];
    }

    vector<long long> E(maxC + 1, 0);
    vector<long long> ans(n + 1, 0);
    vector<long long> savedS(n + 1, 0);
    vector<long long> savedEc(n + 1, 0);
    vector<long long> savedEd(n + 1, 0);
    long long S = 0;

    // Second DFS: maintain the sum of adjusted color contributions on the path.
    st.clear();
    st.push_back(Event{1, 0, 0});
    while (!st.empty()) {
        Event ev = st.back();
        st.pop_back();
        int u = ev.u;
        int p = ev.p;

        if (ev.state == 0) {
            if (u == 1) {
                int c = color[u];
                E[c] = -h[c];
                S = -h[c];
                ans[u] = base - S;
            } else {
                int c = color[p];
                int d = color[u];
                savedS[u] = S;

                if (c != d) {
                    savedEc[u] = E[c];
                    savedEd[u] = E[d];

                    S += (long long)sz[u] - removed[u];
                    E[c] = (long long)sz[u] - removed[u] - h[c];

                    S += -h[d] - E[d];
                    E[d] = -h[d];
                }

                ans[u] = base - S;
            }

            st.push_back(Event{u, p, 1});
            for (int i = (int)adj[u].size() - 1; i >= 0; --i) {
                int v = adj[u][i];
                if (v != p) st.push_back(Event{v, u, 0});
            }
        } else {
            if (u != 1) {
                int pp = parent[u];
                int c = color[pp];
                int d = color[u];

                S = savedS[u];
                if (c != d) {
                    E[c] = savedEc[u];
                    E[d] = savedEd[u];
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
