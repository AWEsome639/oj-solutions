#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    string dummy;
    getline(cin, dummy); // consume newline after t

    while (t--) {
        string line;
        // skip empty lines
        while (getline(cin, line)) {
            if (!line.empty() && line.find('n') != string::npos) break;
        }

        int n = 0, m = 0;
        // parse n and m from header line
        size_t pos = line.find('n');
        if (pos != string::npos) {
            pos = line.find('=', pos);
            if (pos != string::npos) {
                pos++;
                while (pos < line.size() && !isdigit(line[pos])) pos++;
                while (pos < line.size() && isdigit(line[pos])) {
                    n = n * 10 + (line[pos] - '0');
                    pos++;
                }
            }
        }
        pos = line.find('m');
        if (pos != string::npos) {
            pos = line.find('=', pos);
            if (pos != string::npos) {
                pos++;
                while (pos < line.size() && !isdigit(line[pos])) pos++;
                while (pos < line.size() && isdigit(line[pos])) {
                    m = m * 10 + (line[pos] - '0');
                    pos++;
                }
            }
        }

        vector<pair<int,int>> edges;
        // read edge lines until we have m edges
        while ((int)edges.size() < m) {
            string eline;
            if (!getline(cin, eline)) break;
            // parse all integers in this line
            for (size_t i = 0; i < eline.size(); ++i) {
                if (eline[i] == '{') {
                    // find first integer
                    size_t j = i + 1;
                    while (j < eline.size() && !isdigit(eline[j])) j++;
                    int u = 0;
                    while (j < eline.size() && isdigit(eline[j])) {
                        u = u * 10 + (eline[j] - '0');
                        j++;
                    }
                    // find second integer
                    while (j < eline.size() && !isdigit(eline[j])) j++;
                    int v = 0;
                    while (j < eline.size() && isdigit(eline[j])) {
                        v = v * 10 + (eline[j] - '0');
                        j++;
                    }
                    edges.push_back({u, v});
                    i = j; // continue after this pair
                }
            }
        }

        // build adjacency
        vector<vector<int>> adj(n);
        for (auto &e : edges) {
            int u = e.first, v = e.second;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // MCS
        vector<int> weight(n, 0);
        vector<bool> numbered(n, false);
        vector<int> order; // selection order
        priority_queue<pair<int,int>> pq; // (weight, vertex)
        for (int i = 0; i < n; ++i) pq.push({0, i});

        for (int step = 0; step < n; ++step) {
            // get unnumbered max weight
            int v = -1;
            while (!pq.empty()) {
                auto top = pq.top(); pq.pop();
                int w = top.first, u = top.second;
                if (!numbered[u] && weight[u] == w) {
                    v = u;
                    break;
                }
            }
            if (v == -1) {
                // fallback: find any unnumbered
                for (int i = 0; i < n; ++i) if (!numbered[i]) { v = i; break; }
            }
            numbered[v] = true;
            order.push_back(v);
            for (int u : adj[v]) {
                if (!numbered[u]) {
                    weight[u]++;
                    pq.push({weight[u], u});
                }
            }
        }

        // reverse order is elimination order
        vector<int> elim = order;
        reverse(elim.begin(), elim.end());
        vector<int> ordPos(n);
        for (int i = 0; i < n; ++i) ordPos[elim[i]] = i;

        // chordality check
        bool ok = true;
        vector<int> mark(n, -1);
        int stamp = 0;
        for (int i = 0; i < n && ok; ++i) {
            int v = elim[i];
            vector<int> later;
            for (int u : adj[v]) {
                if (ordPos[u] > i) later.push_back(u);
            }
            if (!later.empty()) {
                // find later neighbor with min pos
                int p = later[0];
                for (int u : later) if (ordPos[u] < ordPos[p]) p = u;
                // mark neighbors of p
                stamp++;
                for (int u : adj[p]) mark[u] = stamp;
                // check all other later neighbors are adjacent to p
                for (int u : later) {
                    if (u != p && mark[u] != stamp) {
                        ok = false;
                        break;
                    }
                }
            }
        }

        cout << (ok ? "YES" : "NO") << "\n";
    }

    return 0;
}
