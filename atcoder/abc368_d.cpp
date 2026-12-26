#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    vector<bool> isSpec(N + 1, false);
    for (int i = 0; i < K; i++) {
        int v;
        scanf("%d", &v);
        isSpec[v] = true;
    }
    
    // BFS/DFS to compute subtree counts
    vector<int> parent(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    
    // Iterative DFS from node 1
    stack<int> st;
    st.push(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                st.push(v);
            }
        }
    }
    
    vector<int> cnt(N + 1, 0);
    for (int i = 0; i < N; i++) {
        int u = order[i];
        cnt[u] = isSpec[u] ? 1 : 0;
    }
    
    // Process in reverse order (children before parents)
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        if (parent[u] != -1) {
            cnt[parent[u]] += cnt[u];
        }
    }
    
    int neededEdges = 0;
    for (int u = 2; u <= N; u++) {
        if (cnt[u] > 0 && cnt[u] < K) {
            neededEdges++;
        }
    }
    
    printf("%d\n", neededEdges + 1);
    return 0;
}
