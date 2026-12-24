#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> pref(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) { scanf("%d", &pref[i][j]); --pref[i][j]; }
    vector<vector<int>> rankW(n, vector<int>(n));
    for (int j = 0; j < n; ++j)
        for (int k = 0; k < n; ++k) { int m; scanf("%d", &m); --m; rankW[j][m] = k; }
    vector<int> nxt(n, 0), husband(n, -1), wife(n, -1);
    queue<int> freeMen;
    for (int i = 0; i < n; ++i) freeMen.push(i);
    while (!freeMen.empty()) {
        int m = freeMen.front();
        freeMen.pop();
        if (nxt[m] >= n) continue;
        int w = pref[m][nxt[m]++];
        int cur = husband[w];
        if (cur == -1) { husband[w] = m; wife[m] = w; }
        else if (rankW[w][m] < rankW[w][cur]) {
            husband[w] = m; wife[m] = w; wife[cur] = -1; freeMen.push(cur);
        } else freeMen.push(m);
    }
    for (int j = 0; j < n; ++j) printf("%d\n", husband[j] + 1);
    return 0;
}
