#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int head[MAXN], deg[MAXN], to[MAXN << 1], nxt[MAXN << 1], ecnt;
char ss[MAXN], tt[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        scanf("%s", ss + 1);
        scanf("%s", tt + 1);
        ecnt = 0;
        for (int i = 1; i <= n; i++) { head[i] = -1; deg[i] = 0; }
        bool same = true, sameTEdge = false;
        for (int i = 1; i <= n; i++) if (ss[i] != tt[i]) same = false;
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            scanf("%d%d", &u, &v);
            to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
            to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
            deg[u]++; deg[v]++;
            if (tt[u] == tt[v]) sameTEdge = true;
        }
        if (same) { puts("TAK"); continue; }
        bool oneS = true;
        for (int i = 2; i <= n; i++) if (ss[i] != ss[1]) { oneS = false; break; }
        if (oneS || !sameTEdge) { puts("NIE"); continue; }
        int maxDeg = 0;
        for (int i = 1; i <= n; i++) if (deg[i] > maxDeg) maxDeg = deg[i];
        if (maxDeg >= 3) { puts("TAK"); continue; }
        int ep = 1;
        for (int i = 1; i <= n; i++) if (deg[i] <= 1) { ep = i; break; }
        int rs = 1, rt = 1;
        int prev = 0, cur = ep;
        while (true) {
            int ne = -1;
            for (int e = head[cur]; e != -1; e = nxt[e]) {
                if (to[e] != prev) { ne = to[e]; break; }
            }
            if (ne == -1) break;
            if (ss[cur] != ss[ne]) rs++;
            if (tt[cur] != tt[ne]) rt++;
            prev = cur; cur = ne;
        }
        int num1 = rs;
        if (ss[ep] != tt[ep]) num1--;
        puts(num1 < rt ? "NIE" : "TAK");
    }
    return 0;
}
