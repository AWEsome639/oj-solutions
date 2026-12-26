#include <bits/stdc++.h>
using namespace std;

// ABC277 C: floors are vertices, ladders are undirected edges. Start from
// floor 1 and find the maximum floor in its connected component.
// Coordinate-compress all ladder endpoints (plus floor 1) and run an iterative
// DFS over adjacency lists. O(N log N) for sorting, O(N) memory, no recursion.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N), B(N);
    vector<int> vals;
    vals.reserve(2 * N + 1);
    vals.push_back(1);
    for (int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i];
        vals.push_back(A[i]);
        vals.push_back(B[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int M = (int)vals.size();
    vector<vector<int> > adj(M);
    for (int i = 0; i < N; ++i) {
        int u = (int)(lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin());
        int v = (int)(lower_bound(vals.begin(), vals.end(), B[i]) - vals.begin());
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int start = (int)(lower_bound(vals.begin(), vals.end(), 1) - vals.begin());
    vector<char> vis(M, 0);
    vector<int> st;
    st.push_back(start);
    vis[start] = 1;
    int ans = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        if (vals[u] > ans) ans = vals[u];
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (!vis[v]) {
                vis[v] = 1;
                st.push_back(v);
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
