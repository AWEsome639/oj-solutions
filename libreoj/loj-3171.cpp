#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const int M = 100005;

int n, m, k, a, b;
int head[N], idx;
int head2[N], idx2;
struct Edge { int to, nxt; } e[M << 1], e2[M << 1];
int dist[N], flag[N];
bool vis[N];
long long ans[N];

void add(int u, int v) {
    e[idx].to = v; e[idx].nxt = head[u]; head[u] = idx++;
}
void add2(int u, int v) {
    e2[idx2].to = v; e2[idx2].nxt = head2[u]; head2[u] = idx2++;
}

void bfs1() {
    queue<int> q;
    q.push(k); dist[k] = 0; vis[k] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = head[u]; ~i; i = e[i].nxt) {
            int v = e[i].to;
            if (vis[v]) continue;
            dist[v] = dist[u] + 1;
            vis[v] = true;
            q.push(v);
        }
    }
    for (int i = 1; i <= n; i++) {
        ans[i] = min((long long)dist[i] * a,
                     (long long)(dist[i] / 2) * b + (long long)(dist[i] % 2) * a);
    }
}

void bfs2() {
    memset(vis, false, sizeof(vis));
    memset(dist, 0, sizeof(dist));
    queue<int> q;
    q.push(k); vis[k] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = head[u]; ~i; i = e[i].nxt) {
            int v = e[i].to;
            flag[v] = u;
        }
        for (int i = head[u]; ~i; i = e[i].nxt) {
            int v = e[i].to;
            int pre = -1;
            for (int j = head2[v]; ~j; j = e2[j].nxt) {
                int z = e2[j].to;
                if (flag[z] != u) {
                    if (pre == -1) head2[v] = e2[j].nxt;
                    else e2[pre].nxt = e2[j].nxt;
                    if (!vis[z]) {
                        dist[z] = dist[u] + 1;
                        vis[z] = true;
                        q.push(z);
                    }
                } else {
                    pre = j;
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (vis[i]) ans[i] = min(ans[i], (long long)dist[i] * b);
    }
}

int main() {
    scanf("%d %d %d %d %d", &n, &m, &k, &a, &b);
    memset(head, -1, sizeof(head));
    memset(head2, -1, sizeof(head2));
    for (int i = 1; i <= m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add(u, v); add(v, u);
        add2(u, v); add2(v, u);
    }
    bfs1();
    bfs2();
    for (int i = 1; i <= n; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(n + m sqrt(m)), Memory: O(n + m)
