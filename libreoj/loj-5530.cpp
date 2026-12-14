#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> col(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &col[i]);
    vector<int> head(n + 1, -1), nxt(2 * (n - 1) + 5), to(2 * (n - 1) + 5);
    int ec = 0;
    for (int i = 1; i < n; ++i) {
        int u, v; scanf("%d %d", &u, &v);
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }
    vector<int> dis(n + 1), q(n + 1);
    auto farthest = [&](int s, int banned) -> pair<int, int> {
        for (int i = 1; i <= n; ++i) dis[i] = -1;
        int qh = 0, qt = 0;
        q[qt++] = s;
        dis[s] = 0;
        while (qh < qt) {
            int u = q[qh++];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (dis[v] == -1) {
                    dis[v] = dis[u] + 1;
                    q[qt++] = v;
                }
            }
        }
        int best = s, bd = 0;
        for (int i = 1; i <= n; ++i) {
            if (banned != -1 && col[i] == banned) continue;
            if (dis[i] > bd) { bd = dis[i]; best = i; }
        }
        return make_pair(best, bd);
    };
    pair<int, int> p = farthest(1, -1);
    int s = p.first;
    p = farthest(s, -1);
    int u = p.first, d = p.second;
    if (col[u] != col[s]) {
        printf("%d\n", d);
    } else {
        int d1 = farthest(s, col[s]).second;
        int d2 = farthest(u, col[u]).second;
        printf("%d\n", max(d1, d2));
    }
    return 0;
}
