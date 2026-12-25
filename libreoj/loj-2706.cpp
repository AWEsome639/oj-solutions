#include <bits/stdc++.h>
using namespace std;

// LOJ 2706 / BalticOI 2015 Day1 "Editor"
// Operations 1..n form a persistent monotone stack of active operations.
// a[i] > 0 : edit operation, level 0.
// a[i] < 0 : undo operation, level = -a[i].
// Binary lifting on the parent pointers lets us jump over operations whose
// level is not smaller than the required level.

static const int MAXN = 300000 + 5;
static const int LOG = 20; // 2^19 > 300000
int a[MAXN];
int up[MAXN][LOG];

// In the current version's monotone stack, find the last operation with
// a-value strictly greater than d.  For d < 0 this means level < -d;
// for d = 0 it finds the last active edit operation (a-value > 0).
int findLast(int k, int d) {
    if (a[k] > d) return k;
    for (int j = LOG - 1; j >= 0; --j) {
        if (a[up[k][j]] <= d) k = up[k][j];
    }
    return up[k][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    // a[0] = 0, up[0][j] = 0 by static initialization (sentinels).
    string output;
    output.reserve((size_t)n * 7);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] > 0) {
            // Edit: new version's stack has this edit at its top.
            up[i][0] = i;
        } else {
            // Undo of level -a[i]: find the latest active operation of
            // level <= -a[i]-1, i.e. a-value >= a[i]+1 > a[i], call it x.
            // The new version is the version just before x, with this undo
            // operation pushed on top.
            int x = findLast(i - 1, a[i]);
            up[i][0] = findLast(x - 1, a[i]);
        }
        for (int j = 1; j < LOG; ++j)
            up[i][j] = up[up[i][j - 1]][j - 1];

        int lastEdit = findLast(i, 0);
        output += to_string(a[lastEdit]);
        output.push_back('\n');
    }
    cout << output;
    return 0;
}
