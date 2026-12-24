#include <bits/stdc++.h>
using namespace std;
static bitset<3005> adj[3005];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a][b] = adj[b][a] = 1;
    }
    static int mt[3005]; // 0 = unmatched
    for (int i = 1; i <= n; ++i) {
        if (mt[i]) continue;
        for (int j = i + 1; j <= n; ++j) {
            if (!mt[j] && !adj[i][j]) { mt[i] = j; mt[j] = i; break; }
        }
    }
    int need = n / 3;
    vector<int> out;
    for (int i = 1; i <= n && (int)out.size() < need; ++i)
        if (!mt[i]) out.push_back(i);
    for (size_t i = 0; i < out.size(); ++i) {
        if (i) putchar(' ');
        printf("%d", out[i]);
    }
    puts("");
    return 0;
}
