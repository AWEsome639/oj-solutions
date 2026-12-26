#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) {
        char buf[1005];
        scanf("%s", buf);
        g[i] = buf;
    }
    int total = n * m;
    vector<int> nxt(total);
    vector<int> indeg(total, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int ni = i, nj = j;
            char c = g[i][j];
            if (c == 'N') ni--;
            else if (c == 'S') ni++;
            else if (c == 'E') nj++;
            else if (c == 'W') nj--;
            int id = i * m + j;
            int nid = ni * m + nj;
            nxt[id] = nid;
            indeg[nid]++;
        }
    }
    vector<int> q;
    q.reserve(total);
    for (int i = 0; i < total; i++) if (indeg[i] == 0) q.push_back(i);
    size_t head = 0;
    while (head < q.size()) {
        int u = q[head++];
        int v = nxt[u];
        if (--indeg[v] == 0) q.push_back(v);
    }
    vector<char> vis(total, 0);
    int cycles = 0;
    for (int i = 0; i < total; i++) {
        if (indeg[i] > 0 && !vis[i]) {
            cycles++;
            int cur = i;
            while (!vis[cur]) {
                vis[cur] = 1;
                cur = nxt[cur];
            }
        }
    }
    printf("%d\n", cycles);
    return 0;
}
