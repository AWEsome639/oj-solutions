#include <bits/stdc++.h>
using namespace std;

// Global state for the depth first search over simple paths
static map<int, vector<int> > adj;   // adjacency lists, sorted increasingly
static set<int> visited;             // nodes on the current path
static vector<int> path;             // current path from block 1
static int dest;                     // destination block D

// Depth first search: extend the current path from block x.
// Neighbours are tried in ascending block number order,
// already visited blocks are skipped.
static void dfs(int x)
{
    visited.insert(x);
    path.push_back(x);

    if (x == dest) {
        // reached the destination: print the route and backtrack
        for (size_t i = 0; i < path.size(); ++i) {
            if (i) cout << ' ';
            cout << path[i];
        }
        cout << '\n';
    } else {
        map<int, vector<int> >::iterator it = adj.find(x);
        if (it != adj.end()) {
            const vector<int> &nbrs = it->second;
            for (size_t i = 0; i < nbrs.size(); ++i) {
                int y = nbrs[i];
                if (visited.find(y) == visited.end()) {
                    dfs(y);
                }
            }
        }
    }

    path.pop_back();
    visited.erase(x);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> dest)) return 0;

    int u, v;
    while (cin >> u >> v) {
        if (u == 0 && v == 0) break;
        if (u == v) continue;              // ignore self loops
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // sort each adjacency list increasingly and remove duplicates
    for (map<int, vector<int> >::iterator it = adj.begin(); it != adj.end(); ++it) {
        vector<int> &a = it->second;
        sort(a.begin(), a.end());
        a.erase(unique(a.begin(), a.end()), a.end());
    }

    path.clear();
    visited.clear();
    dfs(1);

    return 0;
}
