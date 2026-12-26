#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W, Q;
    scanf("%d %d %d", &H, &W, &Q);
    long long total = (long long)H * W;
    // For each row, keep a sorted set of columns that still have walls.
    vector<set<int>> rows(H + 1);
    // For each column, keep a sorted set of rows that still have walls.
    vector<set<int>> cols(W + 1);
    for (int i = 1; i <= H; i++) {
        for (int j = 1; j <= W; j++) {
            rows[i].insert(j);
        }
    }
    for (int j = 1; j <= W; j++) {
        for (int i = 1; i <= H; i++) {
            cols[j].insert(i);
        }
    }
    for (int q = 0; q < Q; q++) {
        int r, c;
        scanf("%d %d", &r, &c);
        // Check if there is a wall at (r, c).
        auto it = rows[r].find(c);
        if (it != rows[r].end()) {
            // Destroy the wall at (r, c).
            rows[r].erase(it);
            cols[c].erase(r);
            total--;
        } else {
            // No wall at (r, c). Destroy first walls in four directions.
            // Up: largest row < r in column c.
            auto itc = cols[c].lower_bound(r);
            if (itc != cols[c].begin()) {
                --itc;
                int rr = *itc;
                rows[rr].erase(c);
                cols[c].erase(itc);
                total--;
            }
            // Down: smallest row > r in column c.
            itc = cols[c].upper_bound(r);
            if (itc != cols[c].end()) {
                int rr = *itc;
                rows[rr].erase(c);
                cols[c].erase(itc);
                total--;
            }
            // Left: largest column < c in row r.
            auto itr = rows[r].lower_bound(c);
            if (itr != rows[r].begin()) {
                --itr;
                int cc = *itr;
                cols[cc].erase(r);
                rows[r].erase(itr);
                total--;
            }
            // Right: smallest column > c in row r.
            itr = rows[r].upper_bound(c);
            if (itr != rows[r].end()) {
                int cc = *itr;
                cols[cc].erase(r);
                rows[r].erase(itr);
                total--;
            }
        }
    }
    printf("%lld\n", total);
    return 0;
}
