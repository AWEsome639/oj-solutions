#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    bool firstSet = true;
    while (cin >> n && n != 0) {
        vector<string> l1(n), l2(n);
        for (int i = 0; i < n; ++i) {
            string a, b;
            cin >> a >> b;
            l1[i] = a + " " + b;
        }
        for (int i = 0; i < n; ++i) {
            string a, b;
            cin >> a >> b;
            l2[i] = a + " " + b;
        }

        // collect distinct words
        vector<string> words1, words2;
        for (auto &s : l1) {
            stringstream ss(s);
            string w;
            while (ss >> w) words1.push_back(w);
        }
        for (auto &s : l2) {
            stringstream ss(s);
            string w;
            while (ss >> w) words2.push_back(w);
        }
        sort(words1.begin(), words1.end());
        words1.erase(unique(words1.begin(), words1.end()), words1.end());
        sort(words2.begin(), words2.end());
        words2.erase(unique(words2.begin(), words2.end()), words2.end());

        int m1 = (int)words1.size();
        int m2 = (int)words2.size();
        if (m1 != m2) {
            // not expected, but handle
            if (!firstSet) cout << "\n";
            firstSet = false;
            continue;
        }

        // map word -> id
        unordered_map<string,int> id1, id2;
        for (int i = 0; i < m1; ++i) id1[words1[i]] = i;
        for (int i = 0; i < m2; ++i) id2[words2[i]] = i;

        // parse phrases into pairs
        vector<pair<int,int>> p1(n), p2(n);
        for (int i = 0; i < n; ++i) {
            stringstream ss(l1[i]);
            string a,b;
            ss >> a >> b;
            p1[i] = {id1[a], id1[b]};
        }
        for (int i = 0; i < n; ++i) {
            stringstream ss(l2[i]);
            string a,b;
            ss >> a >> b;
            p2[i] = {id2[a], id2[b]};
        }

        // count matrices
        vector<vector<int>> c1(m1, vector<int>(m1,0)), c2(m2, vector<int>(m2,0));
        for (auto &pr : p1) c1[pr.first][pr.second]++;
        for (auto &pr : p2) c2[pr.first][pr.second]++;

        // row/col sums
        vector<int> row1(m1,0), col1(m1,0), row2(m2,0), col2(m2,0);
        for (int i = 0; i < m1; ++i) {
            for (int j = 0; j < m1; ++j) {
                row1[i] += c1[i][j];
                col1[i] += c1[j][i];
            }
        }
        for (int i = 0; i < m2; ++i) {
            for (int j = 0; j < m2; ++j) {
                row2[i] += c2[i][j];
                col2[i] += c2[j][i];
            }
        }

        // candidate domains
        vector<vector<int>> cand(m1);
        for (int a = 0; a < m1; ++a) {
            for (int x = 0; x < m2; ++x) {
                if (row1[a] == row2[x] && col1[a] == col2[x] && c1[a][a] == c2[x][x]) {
                    cand[a].push_back(x);
                }
            }
        }

        // order by domain size
        vector<int> order(m1);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) {
            return cand[i].size() < cand[j].size();
        });

        vector<int> f(m1, -1);
        vector<bool> used(m2, false);
        bool found = false;

        function<bool(int)> dfs = [&](int idx) {
            if (idx == m1) {
                found = true;
                return true;
            }
            int a = order[idx];
            for (int x : cand[a]) {
                if (used[x]) continue;
                // check with already assigned
                bool ok = true;
                for (int b = 0; b < m1; ++b) {
                    if (f[b] != -1) {
                        int y = f[b];
                        if (c1[a][b] != c2[x][y] || c1[b][a] != c2[y][x]) {
                            ok = false;
                            break;
                        }
                    }
                }
                if (!ok) continue;
                // check loop
                if (c1[a][a] != c2[x][x]) continue;

                // tentatively assign
                f[a] = x;
                used[x] = true;

                // filter domains of unassigned
                vector<vector<int>> saved(m1);
                bool fail = false;
                for (int b : order) {
                    if (f[b] != -1) continue;
                    vector<int> newCand;
                    for (int y : cand[b]) {
                        if (used[y]) continue;
                        bool good = true;
                        // check with current a
                        if (c1[a][b] != c2[x][y] || c1[b][a] != c2[y][x]) good = false;
                        if (good && c1[b][b] != c2[y][y]) good = false;
                        if (good) newCand.push_back(y);
                    }
                    if (newCand.empty()) {
                        fail = true;
                        break;
                    }
                    saved[b] = cand[b];
                    cand[b] = newCand;
                }

                if (!fail) {
                    if (dfs(idx+1)) return true;
                }

                // restore
                for (int b : order) {
                    if (f[b] != -1) continue;
                    if (!saved[b].empty()) cand[b] = saved[b];
                }
                f[a] = -1;
                used[x] = false;
            }
            return false;
        };

        dfs(0);

        // output
        if (!firstSet) cout << "\n";
        firstSet = false;
        vector<pair<string,string>> out;
        for (int i = 0; i < m1; ++i) {
            out.push_back({words1[i], words2[f[i]]});
        }
        sort(out.begin(), out.end());
        for (auto &pr : out) {
            cout << pr.first << "/" << pr.second << "\n";
        }
    }
    return 0;
}
