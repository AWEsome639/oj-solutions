#include <bits/stdc++.h>
using namespace std;

// Get all '#' positions in the grid
vector<pair<int, int>> get_hashes(const vector<string>& grid) {
    int n = grid.size();
    vector<pair<int, int>> res;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (grid[i][j] == '#')
                res.emplace_back(i, j);
    return res;
}

// Rotate positions 90 degrees counter-clockwise around (0,0) in an N x N grid
vector<pair<int, int>> rotate(const vector<pair<int, int>>& pos, int n) {
    vector<pair<int, int>> res;
    for (auto p : pos) {
        int i = p.first, j = p.second;
        // (i, j) -> (n-1-j, i)
        res.emplace_back(n - 1 - j, i);
    }
    return res;
}

// Normalize positions so that the top-left '#' is at (0,0)
vector<pair<int, int>> normalize(const vector<pair<int, int>>& pos) {
    int min_i = INT_MAX, min_j = INT_MAX;
    for (auto p : pos) {
        min_i = min(min_i, p.first);
        min_j = min(min_j, p.second);
    }
    vector<pair<int, int>> res;
    for (auto p : pos) {
        res.emplace_back(p.first - min_i, p.second - min_j);
    }
    sort(res.begin(), res.end());
    return res;
}

int main() {
    int n;
    cin >> n;
    vector<string> S(n), T(n);
    for (int i = 0; i < n; ++i) cin >> S[i];
    for (int i = 0; i < n; ++i) cin >> T[i];

    auto t_hashes = get_hashes(T);
    auto t_norm = normalize(t_hashes);

    auto s_hashes = get_hashes(S);

    for (int rot = 0; rot < 4; ++rot) {
        auto s_norm = normalize(s_hashes);
        if (s_norm == t_norm) {
            cout << "Yes\n";
            return 0;
        }
        s_hashes = rotate(s_hashes, n);
    }
    cout << "No\n";
    return 0;
}
