#include <bits/stdc++.h>
using namespace std;

int dx, dy, k;
vector<pair<int,int>> winds;
vector<char> hasTrue, hasFalse;

int id(int x, int y) { return (x - 1) * dy + (y - 1); }
bool inside(int x, int y) { return x >= 1 && x <= dx && y >= 1 && y <= dy; }

int main() {
    scanf("%d %d %d", &dx, &dy, &k);
    winds.reserve(k);
    for (int w = 0; w < k; w++) {
        int wx, wy, b;
        scanf("%d %d %d", &wx, &wy, &b);
        winds.push_back({wx, wy});
        for (int i = 0; i < b; i++) {
            int x, y;
            scanf("%d %d", &x, &y);
            int u = id(x, y);
            hasTrue.resize(dx * dy, 0);
            hasFalse.resize(dx * dy, 0);
            hasTrue[u] = 1;
            int px = x - wx, py = y - wy;
            if (inside(px, py)) hasFalse[id(px, py)] = 1;
        }
    }
    if (hasTrue.empty()) { hasTrue.assign(dx * dy, 0); hasFalse.assign(dx * dy, 0); }

    // Cells whose predecessor is outside for some wind must be false:
    // otherwise they would be an unobserved boundary.
    for (int x = 1; x <= dx; x++) {
        for (int y = 1; y <= dy; y++) {
            for (auto &wd : winds) {
                if (!inside(x - wd.first, y - wd.second) && !hasTrue[id(x, y)]) hasFalse[id(x, y)] = 1;
            }
        }
    }

    queue<int> qt, qf;
    for (int i = 0; i < dx * dy; i++) {
        if (hasTrue[i]) qt.push(i);
        if (hasFalse[i]) qf.push(i);
    }

    while (!qt.empty() || !qf.empty()) {
        if (!qt.empty()) {
            int u = qt.front(); qt.pop();
            int x = u / dy + 1, y = u % dy + 1;
            for (auto &wd : winds) {
                int px = x - wd.first, py = y - wd.second;
                if (!inside(px, py)) continue;
                int v = id(px, py);
                if (!hasFalse[v] && !hasTrue[v]) { hasTrue[v] = 1; qt.push(v); }
            }
        }
        if (!qf.empty()) {
            int u = qf.front(); qf.pop();
            int x = u / dy + 1, y = u % dy + 1;
            for (auto &wd : winds) {
                int sx = x + wd.first, sy = y + wd.second;
                if (!inside(sx, sy)) continue;
                int v = id(sx, sy);
                if (!hasTrue[v] && !hasFalse[v]) { hasFalse[v] = 1; qf.push(v); }
            }
        }
    }

    for (int y = 1; y <= dy; y++) {
        for (int x = 1; x <= dx; x++) putchar(hasTrue[id(x, y)] ? '#' : '.');
        putchar('\n');
    }
    putchar('\n');
    for (int y = 1; y <= dy; y++) {
        for (int x = 1; x <= dx; x++) putchar(!hasFalse[id(x, y)] ? '#' : '.');
        putchar('\n');
    }
    return 0;
}
// Time: O(dx*dy*k), Memory: O(dx*dy)
