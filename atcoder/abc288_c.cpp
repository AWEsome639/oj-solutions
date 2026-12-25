#include <bits/stdc++.h>
using namespace std;

// Union-Find (Disjoint Set Union) structure
struct UnionFind {
    vector<int> parent, rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for(int i=0; i<n; ++i) parent[i]=i;
    }
    int find(int x) {
        if(parent[x]!=x) parent[x]=find(parent[x]);
        return parent[x];
    }
    bool unite(int x, int y) {
        int rx=find(x), ry=find(y);
        if(rx==ry) return false;
        if(rank[rx]<rank[ry]) parent[rx]=ry;
        else {
            parent[ry]=rx;
            if(rank[rx]==rank[ry]) rank[rx]++;
        }
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    vector<pair<int,int>> edges;
    for(int i=0; i<M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
        edges.emplace_back(a, b);
    }

    vector<bool> visited(N, false);
    int answer = 0;

    for(int i=0; i<N; ++i) {
        if(visited[i]) continue;
        // BFS to find all nodes in this connected component
        queue<int> q;
        vector<int> comp_nodes;
        visited[i]=true;
        q.push(i);
        while(!q.empty()) {
            int v = q.front(); q.pop();
            comp_nodes.push_back(v);
            for(int u : adj[v]) {
                if(!visited[u]) {
                    visited[u]=true;
                    q.push(u);
                }
            }
        }
        // Count number of edges in this component
        // Each edge is counted twice in adj
        long long edge_cnt = 0;
        for(int v : comp_nodes) {
            edge_cnt += adj[v].size();
        }
        edge_cnt /= 2;
        int node_cnt = comp_nodes.size();
        // For a tree: edges = nodes - 1
        // So, need to delete (edges - (nodes-1)) edges to make it acyclic
        answer += (int)(edge_cnt - (node_cnt - 1));
    }
    cout << answer << '\n';
    return 0;
}
