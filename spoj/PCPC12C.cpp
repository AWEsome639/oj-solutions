#include <bits/stdc++.h>
using namespace std;

// Tile: top, right, bottom, left
struct Tile {
    int edge[4];
};

int t;
vector<Tile> tiles;
vector<int> ans;
vector<bool> used;
bool found;

// pos: 0..8, fill in row-major order
void dfs(int pos, vector<int>& cur) {
    if (found) return;
    if (pos == 9) {
        ans = cur;
        found = true;
        return;
    }
    int r = pos / 3, c = pos % 3;
    for (int i = 0; i < 9; ++i) {
        if (used[i]) continue;
        // Check constraints
        bool ok = true;
        if (c > 0) {
            int left_idx = cur[pos - 1];
            if (tiles[left_idx].edge[1] != tiles[i].edge[3]) ok = false;
        }
        if (r > 0) {
            int up_idx = cur[pos - 3];
            if (tiles[up_idx].edge[2] != tiles[i].edge[0]) ok = false;
        }
        if (!ok) continue;
        used[i] = true;
        cur[pos] = i;
        dfs(pos + 1, cur);
        used[i] = false;
        if (found) return;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while (t--) {
        tiles.clear();
        for (int i = 0; i < 9; ++i) {
            string s;
            cin >> s;
            Tile tile;
            for (int j = 0; j < 4; ++j) tile.edge[j] = s[j] - '0';
            tiles.push_back(tile);
        }
        ans.assign(9, -1);
        used.assign(9, false);
        found = false;
        vector<int> cur(9, -1);
        dfs(0, cur);
        for (int i = 0; i < 9; ++i) cout << ans[i] + 1;
        cout << '\n';
    }
    return 0;
}
