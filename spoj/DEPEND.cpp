#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> id;
    vector<vector<int>> deps;
    vector<vector<int>> rev;
    vector<int> indeg;
    vector<bool> available;
    vector<bool> installed;
    vector<int> pending;

    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string pkg;
        iss >> pkg;
        if (pkg == "0") continue;

        int u;
        auto it = id.find(pkg);
        if (it == id.end()) {
            u = (int)id.size();
            id[pkg] = u;
            deps.push_back({});
            rev.push_back({});
            indeg.push_back(0);
            available.push_back(true);
            installed.push_back(false);
            pending.push_back(0);
        } else {
            u = it->second;
            available[u] = true;
        }

        string dep;
        while (iss >> dep) {
            if (dep == "0") break;
            int v;
            auto it2 = id.find(dep);
            if (it2 == id.end()) {
                v = (int)id.size();
                id[dep] = v;
                deps.push_back({});
                rev.push_back({});
                indeg.push_back(0);
                available.push_back(false); // not available
                installed.push_back(false);
                pending.push_back(0);
            } else {
                v = it2->second;
            }
            deps[u].push_back(v);
            rev[v].push_back(u);
            indeg[u]++;
        }
    }

    int n = (int)id.size();
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (available[i] && indeg[i] == 0) {
            q.push(i);
        }
    }

    int count = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (installed[u]) continue;
        installed[u] = true;
        count++;
        for (int v : rev[u]) {
            if (!available[v]) continue;
            indeg[v]--;
            if (indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    cout << count << "\n";
    return 0;
}
