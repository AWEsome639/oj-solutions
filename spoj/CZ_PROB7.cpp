#include <bits/stdc++.h>
// CZ_PROB7 - Put Them on a Circle
// Hamiltonian cycle with adjacency matrix and strong pruning, memoization

using namespace std;

int n, k;
vector<long long> N, V;
vector<vector<bool>> ok;
vector<int> unvisited_list;
vector<int> unvisited_deg;
vector<bool> visited;
unordered_set<uint64_t> memo;

inline uint64_t state_key(uint64_t mask, int cur) {
    return (mask << 6) | cur;
}

// For Warnsdorff: count unvisited neighbors
int count_unvisited_neighbors(int u) {
    int cnt = 0;
    for (int v = 0; v < n; ++v)
        if (!visited[v] && ok[u][v]) ++cnt;
    return cnt;
}

// Prune: for each unvisited u, check if it has at least 2 neighbors in {v,0,unvisited\{u}}
bool strong_prune(int v) {
    // Build set of unvisited
    vector<int> unv;
    for (int i = 0; i < n; ++i)
        if (!visited[i]) unv.push_back(i);
    for (int u : unv) {
        int cnt = 0;
        // neighbor 0
        if (ok[u][0]) ++cnt;
        // neighbor v
        if (ok[u][v]) ++cnt;
        // neighbors in unvisited except u
        for (int w : unv) if (w != u && ok[u][w]) ++cnt;
        if (cnt < 2) return false;
    }
    // Also, if v has no unvisited neighbor and unvisited remains, prune
    if (!unv.empty()) {
        bool has = false;
        for (int u : unv) if (ok[v][u]) { has = true; break; }
        if (!has) return false;
    }
    return true;
}

bool dfs(int cur, int depth, uint64_t visitedMask) {
    if (depth == n) {
        // Check if can close cycle
        return ok[cur][0];
    }
    uint64_t key = 0;
    if (n <= 58) {
        key = state_key(visitedMask, cur);
        if (memo.count(key)) return false;
    }
    // Build candidate next vertices: unvisited neighbors of cur
    vector<pair<int,int>> cand; // (deg, v)
    for (int v = 0; v < n; ++v) {
        if (!visited[v] && ok[cur][v]) {
            // Warnsdorff: count unvisited neighbors
            int deg = 0;
            for (int u = 0; u < n; ++u)
                if (!visited[u] && ok[v][u]) ++deg;
            cand.emplace_back(deg, v);
        }
    }
    sort(cand.begin(), cand.end());
    for (auto &p : cand) {
        int v = p.second;
        visited[v] = true;
        if (strong_prune(v)) {
            uint64_t nextMask = (n <= 58) ? (visitedMask | (1ULL << v)) : 0;
            if (dfs(v, depth+1, nextMask))
                return true;
        }
        visited[v] = false;
    }
    if (n <= 58) memo.insert(key);
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> k;
        N.resize(n);
        V.resize(k);
        for (int i = 0; i < n; ++i) cin >> N[i];
        for (int i = 0; i < k; ++i) cin >> V[i];
        ok.assign(n, vector<bool>(n, true));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) if (i != j) {
                for (int t = 0; t < k; ++t) {
                    if ((N[i]+N[j])%V[t]==0) {
                        ok[i][j] = false;
                        break;
                    }
                }
            } else ok[i][j] = false;
        if (n <= 1) { cout << "yes\n"; continue; }
        visited.assign(n, false);
        visited[0] = true;
        memo.clear();
        bool res = dfs(0, 1, 1ULL);
        cout << (res ? "yes" : "no") << '\n';
    }
    return 0;
}
