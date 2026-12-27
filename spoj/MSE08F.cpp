#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N) {
        vector< set<int> > comps;
        vector<int> compId(N + 1);
        comps.resize(N + 1);
        for (int i = 1; i <= N; ++i) {
            comps[i].insert(i);
            compId[i] = i;
        }
        vector<int> freeIds;
        long long yes = 0, no = 0;
        string op;
        while (cin >> op) {
            if (op == "e") break;
            if (op == "c") {
                int u, v; cin >> u >> v;
                int a = compId[u], b = compId[v];
                if (a == b) continue;
                if (comps[a].size() < comps[b].size()) swap(a, b);
                for (int x : comps[b]) {
                    comps[a].insert(x);
                    compId[x] = a;
                }
                comps[b].clear();
                freeIds.push_back(b);
            } else if (op == "d") {
                int u; cin >> u;
                int r = compId[u];
                if (comps[r].size() == 1) continue; // already isolated
                comps[r].erase(u);
                int id;
                if (!freeIds.empty()) { id = freeIds.back(); freeIds.pop_back(); }
                else { id = (int)comps.size(); comps.push_back(set<int>()); }
                comps[id].insert(u);
                compId[u] = id;
            } else if (op == "q") {
                int u, v; cin >> u >> v;
                if (compId[u] == compId[v]) ++yes;
                else ++no;
            }
        }
        cout << yes << ' ' << no << '\n';
    }
    return 0;
}
