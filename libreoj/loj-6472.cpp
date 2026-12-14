#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int r, c; cin >> r >> c;
    vector<vector<long long>> h(r, vector<long long>(c));
    vector<long long> R(r, 0), C(c, 0);
    long long original = 0, occupied = 0;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> h[i][j];
            original += h[i][j];
            if (h[i][j] > 0) occupied++;
            R[i] = max(R[i], h[i][j]);
            C[j] = max(C[j], h[i][j]);
        }
    }
    long long sumR = 0, sumC = 0;
    int rowsReq = 0, colsReq = 0;
    map<long long, vector<int>> rowBy, colBy;
    for (int i = 0; i < r; i++) {
        sumR += R[i];
        if (R[i] > 0) { rowsReq++; rowBy[R[i]].push_back(i); }
    }
    for (int j = 0; j < c; j++) {
        sumC += C[j];
        if (C[j] > 0) { colsReq++; colBy[C[j]].push_back(j); }
    }
    long long save = 0, matched = 0;
    for (auto &kv : rowBy) {
        long long v = kv.first;
        if (!colBy.count(v)) continue;
        vector<int> &rs = kv.second;
        vector<int> &cs = colBy[v];
        int nr = (int)rs.size(), nc = (int)cs.size();
        vector<vector<int>> adj(nr);
        for (int a = 0; a < nr; a++)
            for (int b = 0; b < nc; b++)
                if (h[rs[a]][cs[b]] > 0) adj[a].push_back(b);
        vector<int> match(nc, -1);
        function<bool(int, vector<int>&)> dfs = [&](int a, vector<int> &vis) -> bool {
            for (int b : adj[a]) {
                if (vis[b]) continue;
                vis[b] = 1;
                if (match[b] == -1 || dfs(match[b], vis)) {
                    match[b] = a; return true;
                }
            }
            return false;
        };
        int m = 0;
        for (int a = 0; a < nr; a++) {
            vector<int> vis(nc, 0);
            if (dfs(a, vis)) m++;
        }
        save += v * m;
        matched += m;
    }
    long long remaining = sumR + sumC - save + occupied - rowsReq - colsReq + matched;
    cout << original - remaining << "\n";
    return 0;
}
// Time: O(r*c*(r+c)), Memory: O(r*c)
