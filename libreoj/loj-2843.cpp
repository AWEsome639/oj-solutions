#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    vector<long long> a((long long)n * m);
    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++)
            scanf("%lld", &a[r * m + c]);

    vector<long long> rowVal(n, LLONG_MIN), colVal(m, LLONG_MIN);
    vector<int> rowPos(n, 0), colPos(m, 0);

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (a[r * m + c] > rowVal[r]) {
                rowVal[r] = a[r * m + c];
                rowPos[r] = c;
            }
        }
    }
    for (int c = 0; c < m; c++) {
        for (int r = 0; r < n; r++) {
            if (a[r * m + c] > colVal[c]) {
                colVal[c] = a[r * m + c];
                colPos[c] = r;
            }
        }
    }

    auto saddle = [&](int r) -> bool {
        int c = rowPos[r];
        return a[r * m + c] == colVal[c];
    };

    long long ans = 0;
    for (int r = 0; r < n; r++)
        if (saddle(r)) ans++;

    while (q--) {
        int x, y;
        long long t;
        scanf("%d %d %lld", &x, &y, &t);
        x--; y--;
        int ry = colPos[y];

        // Before modifying: subtract old saddle contributions of rows whose
        // status may change. Row x's own row max may move; row ry (old column-y
        // maximum) is affected only when its row maximum actually sits in
        // column y (rowPos[ry] == y). Otherwise ry's saddle is decided by
        // another column and must not be touched.
        if (saddle(x)) ans--;
        if (ry != x && rowPos[ry] == y && saddle(ry)) ans--;

        a[x * m + y] = t;
        if (t > rowVal[x]) {
            rowVal[x] = t;
            rowPos[x] = y;
        }
        if (t > colVal[y]) {
            colVal[y] = t;
            colPos[y] = x;
        }

        // After modifying: symmetrically re-add the same set of rows
        // (x, and old column max row ry if its row max is in column y).
        if (saddle(x)) ans++;
        if (ry != x && rowPos[ry] == y && saddle(ry)) ans++;

        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(nm + q), Memory: O(nm)
