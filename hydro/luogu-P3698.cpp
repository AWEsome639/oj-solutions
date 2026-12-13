#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int V, N;
    if (!(cin >> V >> N)) return 0;

    vector<vector<int>> graph(V);
    for (int i = 0; i < V - 1; ++i) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    vector<int> depth(V, -1);
    vector<int> st;
    st.push_back(0);
    depth[0] = 0;

    int maxDepth = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        maxDepth = max(maxDepth, depth[u]);

        for (int v : graph[u]) {
            if (depth[v] == -1) {
                depth[v] = depth[u] + 1;
                st.push_back(v);
            }
        }
    }

    int mainPathDepth = min(maxDepth, N);
    int answer = mainPathDepth + 1 + (N - mainPathDepth) / 2;
    answer = min(answer, V);

    cout << answer << '\n';
    return 0;
}
