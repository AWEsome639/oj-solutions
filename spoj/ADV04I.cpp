#include <bits/stdc++.h>
using namespace std;

// Grid of cells that still need to be covered.
int R, C;
bool cell[25][25];

// Backtracking: cover the first uncovered cell with a horizontal or vertical domino.
bool tile(int placed) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!cell[i][j]) continue;
            // try horizontal domino (i,j)-(i,j+1)
            if (j + 1 < C && cell[i][j + 1]) {
                cell[i][j] = false;
                cell[i][j + 1] = false;
                if (tile(placed + 1)) {
                    cell[i][j] = true;
                    cell[i][j + 1] = true;
                    return true;
                }
                cell[i][j] = true;
                cell[i][j + 1] = true;
            }
            // try vertical domino (i,j)-(i+1,j)
            if (i + 1 < R && cell[i + 1][j]) {
                cell[i][j] = false;
                cell[i + 1][j] = false;
                if (tile(placed + 1)) {
                    cell[i][j] = true;
                    cell[i + 1][j] = true;
                    return true;
                }
                cell[i][j] = true;
                cell[i + 1][j] = true;
            }
            // this cell cannot be covered anymore
            return false;
        }
    }
    return true; // all cells covered
}

vector<vector<int> > parts;

// generate all partitions of "remaining" with parts <= maxRow (non-increasing)
void genParts(int remaining, int maxRow, vector<int>& cur) {
    if (remaining == 0) {
        parts.push_back(cur);
        return;
    }
    int top = remaining < maxRow ? remaining : maxRow;
    for (int r = top; r >= 1; r--) {
        cur.push_back(r);
        genParts(remaining - r, r, cur);
        cur.pop_back();
    }
}

int countFor(int n) {
    parts.clear();
    vector<int> cur;
    genParts(n, n, cur);
    int total = 0;
    for (size_t k = 0; k < parts.size(); k++) {
        const vector<int>& p = parts[k];
        int sum = 0;
        for (size_t i = 0; i < p.size(); i++) sum += p[i];
        if (sum != n) continue;
        if (n % 2 != 0) continue; // odd number of cells can never be tiled
        R = (int)p.size();
        C = p.empty() ? 0 : p[0];
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                cell[i][j] = (j < p[i]);
        if (tile(0)) total++;
    }
    return total;
}

int main() {
    // precompute answers for all possible n
    vector<int> ans(21, 0);
    for (int n = 1; n <= 20; n++) ans[n] = countFor(n);

    int T;
    if (!(cin >> T)) return 0;
    for (int t = 0; t < T; t++) {
        int n;
        cin >> n;
        if (n < 1) n = 1;
        if (n > 20) n = 20;
        cout << ans[n] << "\n";
    }
    return 0;
}
