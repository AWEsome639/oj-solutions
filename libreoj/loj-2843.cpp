#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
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

        if (saddle(x)) ans--;
        if (ry != x && saddle(ry)) ans--;

        a[x * m + y] = t;
        if (t > rowVal[x]) {
            rowVal[x] = t;
            rowPos[x] = y;
        }
        if (t > colVal[y]) {
            colVal[y] = t;
            colPos[y] = x;
        }

        int ny = colPos[y];
        if (saddle(x)) ans++;
        if (ny != x && saddle(ny)) ans++;

        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(nm + q), Memory: O(nm)
