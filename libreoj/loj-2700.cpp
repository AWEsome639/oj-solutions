#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> fa(n + 1, 0), v(n + 1, 0), cap(n + 1, 0);
    int rt = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%d %d", &fa[i], &v[i]);
        if (fa[i] == i) { fa[i] = 0; rt = i; }
    }

    vector<int> mx(n + 1, 0);
    for (int i = 1; i <= n; i++) mx[i] = i;
    for (int i = 1; i <= n; i++) if (v[i] > 0) mx[v[i]] = 0;
    for (int i = 1; i <= n; i++) if (mx[i] != i) mx[i] = mx[i - 1];

    for (int i = 1; i <= n; i++) {
        if (v[i] > 0) continue;
        if (fa[i] == 0) cap[i] = n;
        else if (v[fa[i]] > 0) cap[i] = mx[v[fa[i]] - 1];
        else cap[i] = mx[cap[fa[i]] - 1];
    }

    vector<vector<int>> byCap(n + 1);
    for (int i = 1; i <= n; i++) if (v[i] == 0) byCap[cap[i]].push_back(i);

    int sum = 0;
    for (int i = 1; i <= n; i++) {
        if (mx[i] != i) { sum++; continue; }
        int cnt = (int)byCap[i].size();
        if (cnt == 1 && sum == i - 1) v[byCap[i][0]] = i;
        sum += cnt;
    }

    for (int i = 1; i <= n; i++) printf("%d\n", v[i]);
    return 0;
}
// Time: O(n), Memory: O(n)
