#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, r, c;
    int testCase = 1;
    while (cin >> n >> r >> c) {
        if (n == 0 && r == 0 && c == 0) break;
        vector<vector<string>> grids(n, vector<string>(r));
        for (int i = 0; i < r; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> grids[j][i];
            }
        }
        // Note: we read n strings per row, but the input has r lines each containing n grids separated by spaces.
        // The above loop reads n strings per row, but we need to read r lines, each with n strings.
        // The above code is wrong because we read n strings per row, but we need to read r lines, each with n strings.
        // Let's fix: read r lines, each line has n grids separated by spaces.
        // But we already read r lines? Actually we read r lines, each line we read n strings.
        // But the input format: r lines, each containing n grids separated by single spaces.
        // So we should read r lines, each line we read n strings.
        // The above loop reads r lines, each line we read n strings, that's correct.
        // But we used cin >> s inside loop, which reads whitespace-separated tokens, so it will read n strings per row.
        // That's fine.
        // However, we need to ensure we read exactly r lines, each with n strings.
        // The above loop does that.
        // But we also need to handle the case where line width <=79, but that's fine.
        // So grids[j][i] is the i-th row of symbol j.
        // Now we have n symbols, each r rows, each row string of length c.
        // Now we need to find for each symbol a set of 1 or 2 pixels.
        // We'll precompute for each symbol the list of 'o' positions in row-major order.
        vector<vector<pair<int,int>>> opos(n);
        for (int s = 0; s < n; ++s) {
            for (int i = 0; i < r; ++i) {
                for (int j = 0; j < c; ++j) {
                    if (grids[s][i][j] == 'o') {
                        opos[s].push_back({i, j});
                    }
                }
            }
        }
        // For each symbol, we need to choose 1 or 2 pixels.
        // We'll store chosen pixels for each symbol: vector<pair<int,int>> chosen (size 1 or 2)
        vector<vector<pair<int,int>>> chosen(n);
        bool possible = true;
        for (int s = 0; s < n; ++s) {
            // Try single pixels in row-major order
            bool found = false;
            for (auto p : opos[s]) {
                // check all other symbols have '.' at p
                bool ok = true;
                for (int t = 0; t < n; ++t) {
                    if (t == s) continue;
                    if (grids[t][p.first][p.second] == 'o') {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    chosen[s].push_back(p);
                    found = true;
                    break;
                }
            }
            if (found) continue;
            // Try pairs
            // Generate all pairs (p<q) in row-major order of p then q
            // We'll iterate over all pairs from opos[s]
            int m = (int)opos[s].size();
            bool foundPair = false;
            for (int a = 0; a < m && !foundPair; ++a) {
                for (int b = a+1; b < m && !foundPair; ++b) {
                    pair<int,int> p = opos[s][a];
                    pair<int,int> q = opos[s][b];
                    // check no other symbol has 'o' at both p and q
                    bool ok = true;
                    for (int t = 0; t < n; ++t) {
                        if (t == s) continue;
                        if (grids[t][p.first][p.second] == 'o' && grids[t][q.first][q.second] == 'o') {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        chosen[s].push_back(p);
                        chosen[s].push_back(q);
                        foundPair = true;
                        break;
                    }
                }
            }
            if (!foundPair) {
                possible = false;
                break;
            }
        }
        cout << "Test " << testCase++ << "\n";
        if (!possible) {
            cout << "impossible\n";
        } else {
            // Print grids with chosen pixels replaced by '#'
            // We need to output r lines, each containing n grids separated by single spaces.
            // For each symbol, we have chosen pixels (1 or 2). Replace 'o' with '#' at those positions.
            // We'll create a copy of grids and modify.
            vector<vector<string>> out = grids;
            for (int s = 0; s < n; ++s) {
                for (auto p : chosen[s]) {
                    out[s][p.first][p.second] = '#';
                }
            }
            for (int i = 0; i < r; ++i) {
                for (int s = 0; s < n; ++s) {
                    if (s) cout << " ";
                    cout << out[s][i];
                }
                cout << "\n";
            }
        }
    }
    return 0;
}
