#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;

        vector<vector<char>> adj(n, vector<char>(n, 0));
        for (int i = 0; i < m; ++i) {
            int x, y;
            cin >> x >> y;
            --x; --y;
            if (x == y) continue;
            adj[x][y] = adj[y][x] = 1;
        }

        vector<int> label(n, 0), used(n, 0), order(n);
        // Maximum Cardinality Search: order[0] last eliminated, order[n-1] first
        for (int k = 0; k < n; ++k) {
            int u = -1, best = -1;
            for (int i = 0; i < n; ++i)
                if (!used[i] && label[i] > best) { best = label[i]; u = i; }
            used[u] = 1;
            order[k] = u;
            for (int v = 0; v < n; ++v)
                if (adj[u][v] && !used[v]) ++label[v];
        }

        vector<int> pos(n);
        // MCS order[0] selected first; the perfect elimination ordering is its reverse.
        vector<int> elim(order.rbegin(), order.rend());
        for (int i = 0; i < n; ++i) pos[elim[i]] = i;

        bool perfect = true;
        // Verify the elimination ordering is a perfect elimination ordering.
        for (int k = 0; k < n && perfect; ++k) {
            int u = elim[k];
            vector<int> nb;
            for (int v = 0; v < n; ++v)
                if (adj[u][v] && pos[v] > k) nb.push_back(v);
            if (nb.size() < 2) continue;
            int r = nb[0];
            for (int v : nb) if (pos[v] < pos[r]) r = v;
            for (int v : nb)
                if (v != r && !adj[r][v]) { perfect = false; break; }
        }

        cout << (perfect ? "Perfect" : "Imperfect") << "\n\n";
    }
    return 0;
}
