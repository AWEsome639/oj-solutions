#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    if (!(cin >> t)) return 0;
    mt19937 rng(123456789u);
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int> > adj(n + 1);
        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        int target = n / 4; // groups needed for >=75% coverage (n divisible by4)
        vector<char> active(n + 1, 1);
        vector<array<int,3> > groups;
        groups.reserve(n / 3 + 2);
        auto greedyFill = [&]() {
            for (int v = 1; v <= n; v++) {
                if (!active[v]) continue;
                int nb[3], k = 0;
                for (int u : adj[v]) if (active[u]) { if (k < 2) nb[k] = u; k++; }
                if (k >= 2) {
                    groups.push_back({v, nb[0], nb[1]});
                    active[v] = active[nb[0]] = active[nb[1]] = 0;
                }
            }
        };
        // initial greedy prioritizing vertices of active degree 2
        {
            vector<int> adeg(n + 1);
            for (int i = 1; i <= n; i++) adeg[i] = (int)adj[i].size();
            deque<int> q;
            for (int i = 1; i <= n; i++) if (adeg[i] == 2) q.push_back(i);
            auto removeGroup = [&](int v, int x, int y) {
                active[v] = active[x] = active[y] = 0;
                int mem[3] = {v, x, y};
                for (int k = 0; k < 3; k++) {
                    int u = mem[k];
                    for (int w : adj[u]) {
                        if (!active[w]) continue;
                        adeg[w]--;
                        if (adeg[w] == 2) q.push_back(w);
                    }
                }
                adeg[v] = adeg[x] = adeg[y] = 0;
            };
            while (true) {
                bool added = false;
                while (!q.empty()) {
                    int v = q.front(); q.pop_front();
                    if (!active[v] || adeg[v] != 2) continue;
                    int nb[2], k = 0;
                    for (int w : adj[v]) if (active[w]) { if (k < 2) nb[k] = w; k++; }
                    if (k != 2) continue;
                    groups.push_back({v, nb[0], nb[1]});
                    removeGroup(v, nb[0], nb[1]);
                    added = true;
                }
                int pick = -1;
                for (int i = 1; i <= n; i++) if (active[i] && adeg[i] >= 2) { pick = i; break; }
                if (pick == -1) break;
                int nb[2], k = 0;
                for (int w : adj[pick]) if (active[w]) { if (k < 2) nb[k] = w; k++; }
                if (k < 2) { active[pick] = 0; adeg[pick] = 0; continue; }
                groups.push_back({pick, nb[0], nb[1]});
                removeGroup(pick, nb[0], nb[1]);
                added = true;
                (void)added;
            }
        }
        greedyFill(); // ensure maximal among active
        vector<int> stamp(n + 1, 0), loc(n + 1, 0);
        int token = 0;
        vector<int> S;
        vector<unsigned int> triMasks;
        auto tryReplace = [&](int gi) -> bool {
            // group vertices currently inactive; free set includes them + active vertices
            int gv[3] = {groups[gi][0], groups[gi][1], groups[gi][2]};
            token++;
            S.clear();
            auto addV = [&](int v) {
                if (stamp[v] != token) { stamp[v] = token; S.push_back(v); }
            };
            for (int k = 0; k < 3; k++) addV(gv[k]);
            // active neighbors of group vertices
            vector<int> firstLayer;
            for (int k = 0; k < 3; k++) {
                int g = gv[k];
                for (int u : adj[g]) {
                    if (active[u]) {
                        if (stamp[u] != token) { stamp[u] = token; S.push_back(u); firstLayer.push_back(u); }
                    }
                }
            }
            // active neighbors of those active neighbors (U is matching, small)
            for (int u : firstLayer) {
                for (int w : adj[u]) if (active[w]) addV(w);
            }
            int sz = (int)S.size();
            if (sz < 6) return false;
            for (int i = 0; i < sz; i++) loc[S[i]] = i;
            triMasks.clear();
            // enumerate valid triples in S; center + pair of its neighbors
            for (int i = 0; i < sz; i++) {
                int v = S[i];
                int nb[8], k = 0;
                for (int u : adj[v]) {
                    if (stamp[u] == token) {
                        nb[k++] = loc[u];
                    }
                }
                for (int a = 0; a < k; a++) {
                    for (int b = a + 1; b < k; b++) {
                        unsigned int mask = (1u << i) | (1u << nb[a]) | (1u << nb[b]);
                        triMasks.push_back(mask);
                    }
                }
            }
            sort(triMasks.begin(), triMasks.end());
            triMasks.erase(unique(triMasks.begin(), triMasks.end()), triMasks.end());
            int C = (int)triMasks.size();
            int f1 = -1, f2 = -1;
            for (int a = 0; a < C && f1 == -1; a++) {
                for (int b = a + 1; b < C; b++) {
                    if ((triMasks[a] & triMasks[b]) == 0) { f1 = a; f2 = b; break; }
                }
            }
            if (f1 == -1) return false;
            // apply replacement: remove group gi
            groups[gi] = groups.back();
            groups.pop_back();
            // old group vertices become active first
            for (int k = 0; k < 3; k++) active[gv[k]] = 1;
            // add the two triples
            unsigned int ms[2] = {triMasks[f1], triMasks[f2]};
            for (int t = 0; t < 2; t++) {
                int ids[3], c = 0;
                for (int i = 0; i < sz; i++) if (ms[t] & (1u << i)) ids[c++] = S[i];
                groups.push_back({ids[0], ids[1], ids[2]});
                active[ids[0]] = active[ids[1]] = active[ids[2]] = 0;
            }
            greedyFill();
            return true;
        };
        while ((int)groups.size() < target) {
            bool moved = false;
            for (int gi = 0; gi < (int)groups.size(); gi++) {
                if (tryReplace(gi)) { moved = true; break; }
            }
            if (!moved) break;
        }
        // If still short, try randomized greedy restarts and keep best
        int restarts = 0;
        while ((int)groups.size() < target && restarts < 30) {
            restarts++;
            // random greedy: pick random active vertex with >=2 active neighbors repeatedly
            vector<char> act2(n + 1, 1);
            vector<array<int,3> > g2;
            vector<int> order(n);
            iota(order.begin(), order.end(), 1);
            while (true) {
                shuffle(order.begin(), order.end(), rng);
                bool changed = false;
                for (int idx = 0; idx < n; idx++) {
                    int v = order[idx];
                    if (!act2[v]) continue;
                    int nb[3], k = 0;
                    for (int u : adj[v]) if (act2[u]) { if (k < 2) nb[k] = u; k++; }
                    if (k < 2) continue;
                    g2.push_back({v, nb[0], nb[1]});
                    act2[v] = act2[nb[0]] = act2[nb[1]] = 0;
                    changed = true;
                    if ((int)g2.size() >= target) break;
                }
                if (!changed || (int)g2.size() >= target) break;
            }
            if (g2.size() > groups.size()) {
                groups.swap(g2);
                active = act2;
                // run repair moves on this packing too
                while ((int)groups.size() < target) {
                    bool moved = false;
                    for (int gi = 0; gi < (int)groups.size(); gi++) {
                        if (tryReplace(gi)) { moved = true; break; }
                    }
                    if (!moved) break;
                }
            }
        }
        cout << groups.size() << '\n';
        for (auto &g : groups) cout << g[0] << ' ' << g[1] << ' ' << g[2] << '\n';
    }
    return 0;
}
