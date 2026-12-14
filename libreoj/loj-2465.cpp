#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<int> c;
int m, l;
vector<int> x, y;

int main() {
    scanf("%d %d", &n, &k);
    c.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    scanf("%d %d", &m, &l);
    x.resize(m); y.resize(l);
    vector<char> inX(k + 1, 0), inY(k + 1, 0);
    for (int i = 0; i < m; i++) { scanf("%d", &x[i]); inX[x[i]] = 1; }
    for (int i = 0; i < l; i++) { scanf("%d", &y[i]); inY[y[i]] = 1; }
    int z = x[m - 1];

    vector<int> rightPref(n + 2, 0), leftPref(n + 2, 0);
    vector<char> seenB(k + 1, 0), seenC(k + 1, 0);
    int px = 0;
    for (int i = 1; i <= n; i++) {
        int col = c[i];
        if (px < m && col == x[px] && !seenB[col]) {
            seenB[col] = 1;
            px++;
        }
        rightPref[i] = px;
    }
    int py = 0;
    for (int i = n; i >= 1; i--) {
        int col = c[i];
        if (py < l && col == y[py] && !seenC[col]) {
            seenC[col] = 1;
            py++;
        }
        leftPref[i] = py;
    }

    vector<int> total(k + 1, 0), before(k + 1, 0), after(k + 1, 0);
    for (int i = 1; i <= n; i++) total[c[i]]++;
    for (int i = 1; i <= n; i++) after[c[i]] = total[c[i]];

    int activeAllowed = 0;
    vector<char> active(k + 1, 0);
    vector<int> ans;
    for (int i = 1; i <= n; i++) {
        int col = c[i];
        after[col]--;
        before[col]++;
        bool nowActive = (before[col] > 0 && after[col] > 0);
        if (!inX[col] && !inY[col] && col != z) {
            if (nowActive && !active[col]) activeAllowed++;
            else if (!nowActive && active[col]) activeAllowed--;
        }
        active[col] = nowActive;
        if (c[i] == z && rightPref[i] == m && leftPref[i] == l && activeAllowed > 0) {
            ans.push_back(i);
        }
    }
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) {
        printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    }
    if (ans.empty()) printf("\n");
    return 0;
}
// Time: O(n + k), Memory: O(n + k)
