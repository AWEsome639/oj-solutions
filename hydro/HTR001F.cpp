#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    double kd;
    if (scanf("%d %lf", &n, &kd) != 2) return 0;
    string b(n, 'Y');
    string g(n, 'Y');
    auto query = [&](const string& s) -> int {
        fwrite(s.data(), 1, s.size(), stdout);
        fputc('\n', stdout);
        fflush(stdout);
        int c;
        if (scanf("%d", &c) != 1) exit(0);
        return c;
    };
    int t = query(g);
    if (t == n) return 0;
    int idx = 0, knownY = 0;
    while (idx + 4 <= n) {
        fill(g.begin(), g.end(), 'Y');
        g[idx] = g[idx + 1] = 'N';
        int cA = query(g);
        if (cA == n) return 0;
        if (cA == t - 2) {
            b[idx] = b[idx + 1] = 'Y';
            knownY += 2; idx += 2; continue;
        }
        if (cA == t + 2) {
            b[idx] = b[idx + 1] = 'N';
            idx += 2; continue;
        }
        fill(g.begin(), g.end(), 'Y');
        g[idx] = 'Y';
        g[idx + 1] = g[idx + 2] = g[idx + 3] = 'N';
        int c1 = query(g);
        if (c1 == n) return 0;
        fill(g.begin(), g.end(), 'Y');
        g[idx] = 'N'; g[idx + 1] = 'Y'; g[idx + 2] = 'N'; g[idx + 3] = 'Y';
        int c2 = query(g);
        if (c2 == n) return 0;
        if (c1 == t - 3) {
            b[idx] = 'N'; b[idx + 1] = b[idx + 2] = b[idx + 3] = 'Y';
        } else if (c1 == t - 1) {
            if (c2 == t - 2) { b[idx] = 'Y'; b[idx + 1] = 'N'; b[idx + 2] = 'Y'; b[idx + 3] = 'Y'; }
            else if (c2 == t) { b[idx] = 'N'; b[idx + 1] = 'Y'; b[idx + 2] = 'Y'; b[idx + 3] = 'N'; }
            else if (c2 == t + 2) { b[idx] = 'N'; b[idx + 1] = 'Y'; b[idx + 2] = 'N'; b[idx + 3] = 'Y'; }
        } else if (c1 == t + 1) {
            if (c2 == t - 2) { b[idx] = 'Y'; b[idx + 1] = 'N'; b[idx + 2] = 'Y'; b[idx + 3] = 'N'; }
            else if (c2 == t) { b[idx] = 'Y'; b[idx + 1] = 'N'; b[idx + 2] = 'N'; b[idx + 3] = 'Y'; }
            else if (c2 == t + 2) { b[idx] = 'N'; b[idx + 1] = 'Y'; b[idx + 2] = 'N'; b[idx + 3] = 'N'; }
        } else if (c1 == t + 3) {
            b[idx] = 'Y'; b[idx + 1] = b[idx + 2] = b[idx + 3] = 'N';
        }
        for (int tt = idx; tt < idx + 4; tt++) if (b[tt] == 'Y') knownY++;
        idx += 4;
    }
    int m = n - idx;
    int remY = t - knownY;
    if (m == 0) {
        query(b);
        return 0;
    }
    vector<int> masks;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount((unsigned)mask) == remY) masks.push_back(mask);
    }
    for (size_t mi = 0; mi < masks.size(); mi++) {
        int mask = masks[mi];
        for (int j = 0; j < m; j++) b[idx + j] = ((mask >> j) & 1) ? 'Y' : 'N';
        int c = query(b);
        if (c == n) return 0;
    }
    return 0;
}
