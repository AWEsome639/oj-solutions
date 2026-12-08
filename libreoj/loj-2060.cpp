// LOJ #2060 「HAOI2016」食物链：DAG 上统计 入度0 -> 出度0 的路径条数（孤立点不算）
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> head(n + 1, -1);
    vector<int> to((size_t)(m > 0 ? m : 1)), nxt((size_t)(m > 0 ? m : 1));
    vector<int> indeg(n + 1, 0), indeg0(n + 1, 0), outdeg(n + 1, 0);
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) break;
        to[ec] = b;
        nxt[ec] = head[a];
        head[a] = ec++;
        indeg[b]++;
        indeg0[b]++;
        outdeg[a]++;
    }
    vector<long long> dp(n + 1, 0);
    vector<int> q(n + 1);
    int qh = 0, qt = 0;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) { dp[i] = 1; q[qt++] = i; }
    while (qh < qt) {
        int u = q[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            dp[v] += dp[u];
            if (--indeg[v] == 0) q[qt++] = v;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++)
        if (outdeg[i] == 0 && indeg0[i] > 0) ans += dp[i];
    printf("%lld\n", ans);
    return 0;
}
