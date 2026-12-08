// LOJ 521 「LibreOJ β Round #3」绯色 IOI（抵达）
// 结论：设 s(v)=与 v 相邻的点中危险度最小者，题设 s 为单射 => s 必是完美匹配
//   （树中不存在长度>=3 的环，故 s 的每个环只能是长度 2）。
// 树若有完美匹配则唯一（叶子剥离确定）。匹配确定后得到偏序：
//   匹配边 (u,v)：u 的其它邻点 w 满足 rank(v) < rank(w)；v 的其它邻点同理。
// 合法答案 = 该 DAG 的字典序最小拓扑序（小根堆每次取最小编号）。
#include <bits/stdc++.h>
using namespace std;

static char *ibuf, *ip, *iend;
static char obuf[1 << 22], *op = obuf;
static inline int readInt() {
    while (ip < iend && (*ip < '0' || *ip > '9') && *ip != '-') ++ip;
    int sgn = 1;
    if (ip < iend && *ip == '-') { sgn = -1; ++ip; }
    int x = 0;
    while (ip < iend && *ip >= '0' && *ip <= '9') { x = x * 10 + (*ip - '0'); ++ip; }
    return x * sgn;
}
static inline void wInt(int x) {
    if (x < 0) { *op++ = '-'; x = -x; }
    char t[16];
    int k = 0;
    do { t[k++] = char('0' + x % 10); x /= 10; } while (x);
    while (k) *op++ = t[--k];
}

int main() {
    ibuf = (char *)malloc(1 << 26);
    iend = ibuf + fread(ibuf, 1, 1 << 26, stdin);
    ip = ibuf;
    int n = readInt();
    if (n <= 0) { puts("-1"); return 0; }
    int maxE = 2 * (n > 1 ? n - 1 : 0) + 2;
    vector<int> head(n + 2, 0), nxt(maxE, 0), to(maxE, 0);
    int ec = 1;   // 0 为哨兵
    for (int i = 0; i < n - 1; i++) {
        int u = readInt(), v = readInt();
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }
    if (n & 1) { puts("-1"); return 0; }

    vector<int> deg(n + 1), alive(n + 1, 1), mt(n + 1, 0), stk;
    stk.reserve(n + 1);
    for (int i = 1; i <= n; i++) {
        int c = 0;
        for (int e = head[i]; e; e = nxt[e]) ++c;
        deg[i] = c;
        if (c <= 1) stk.push_back(i);
    }
    bool bad = false;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        if (!alive[u]) continue;
        if (deg[u] == 0) { bad = true; break; }
        if (deg[u] > 1) continue;
        int v = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int w = to[e];
            if (alive[w]) { v = w; break; }
        }
        if (!v) { bad = true; break; }
        alive[u] = 0; alive[v] = 0;
        mt[u] = v; mt[v] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int w = to[e];
            if (alive[w] && --deg[w] <= 1) stk.push_back(w);
        }
        for (int e = head[v]; e; e = nxt[e]) {
            int w = to[e];
            if (alive[w] && --deg[w] <= 1) stk.push_back(w);
        }
        deg[u] = deg[v] = 0;
    }
    if (bad) { puts("-1"); return 0; }
    for (int i = 1; i <= n; i++)
        if (alive[i]) { puts("-1"); return 0; }

    // 约束图（CSR）：rank(v) < rank(w) => 边 v -> w
    vector<int> indeg(n + 2, 0), outdeg(n + 2, 0);
    for (int u = 1; u <= n; u++) {
        if (mt[u] < u) continue;   // 每对只处理一次（u 较大）
        int v = mt[u];
        for (int e = head[u]; e; e = nxt[e]) if (to[e] != v) { outdeg[v]++; indeg[to[e]]++; }
        for (int e = head[v]; e; e = nxt[e]) if (to[e] != u) { outdeg[u]++; indeg[to[e]]++; }
    }
    vector<int> start(n + 3, 0);
    for (int i = 1; i <= n; i++) start[i + 1] = start[i] + outdeg[i];
    vector<int> cadj(start[n + 1] > 0 ? start[n + 1] : 1);
    {
        vector<int> cur(start.begin(), start.end());
        for (int u = 1; u <= n; u++) {
            if (mt[u] < u) continue;
            int v = mt[u];
            for (int e = head[u]; e; e = nxt[e]) if (to[e] != v) cadj[cur[v]++] = to[e];
            for (int e = head[v]; e; e = nxt[e]) if (to[e] != u) cadj[cur[u]++] = to[e];
        }
    }
    int cadjN = start[n + 1];

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) pq.push(i);
    int done = 0;
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        wInt(u);
        *op++ = (++done == n) ? '\n' : ' ';
        for (int k = start[u]; k < start[u + 1]; k++) {
            int w = cadj[k];
            if (--indeg[w] == 0) pq.push(w);
        }
    }
    (void)cadjN;
    if (done != n) { puts("-1"); return 0; }
    fwrite(obuf, 1, op - obuf, stdout);
    return 0;
}
