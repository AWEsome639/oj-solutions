// UOJ #107 【APIO2013】ROBOTS
// 模型：n<=9；复合机器人永远是连续区间 [l,r]（只与相邻编号兼容）。
// 移动预计算：(格子,方向) 为状态，若沿轨迹回到旧状态 => 死循环 => 该次推动不可用。
// 区间 DP + 单元最短路（Dijkstra）：dp[l][r][v] = 把机器人 l..r 合成一个并停在 v 的最少推动数。
// 转移：dp[l][r][v] = min_k dp[l][k][v] + dp[k+1][r][v]，再做一次多源最短路（每推一次代价 1）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <utility>
#include <functional>
#include <algorithm>
using namespace std;

static const int INF = 0x3f3f3f3f;
static int n, W, H, N;
static vector<char> g;        // 网格字符
static vector<int> landCell;  // [cell*4+dir] 落点；-1 = 死循环不可用
static int ddx[4] = {1, 0, -1, 0};
static int ddy[4] = {0, 1, 0, -1};

// 转向器作用于“当前所在格子”：'A' 逆时针(视觉)，'C' 顺时针
static inline int rotOf(int cell, int d) {
    char c = g[cell];
    if (c == 'C') return (d + 1) & 3;
    if (c == 'A') return (d + 3) & 3;
    return d;
}

static void precompute() {
    int S = N * 4;
    landCell.assign(S, -2);      // -2 未算，-1 死循环，>=0 落点
    vector<int> onp(S, -1);
    vector<int> path;
    path.reserve(4096);
    int walk = 0;
    for (int s0 = 0; s0 < S; ++s0) {
        if (landCell[s0] != -2) continue;
        path.clear();
        int cur = s0, out;
        for (;;) {
            if (landCell[cur] != -2) { out = landCell[cur]; break; }
            if (onp[cur] == walk) { out = -1; break; }
            onp[cur] = walk;
            path.push_back(cur);
            int cell = cur >> 2, d = cur & 3;
            int e = rotOf(cell, d);
            int x = (cell % W) + ddx[e], y = (cell / W) + ddy[e];
            if (x < 0 || x >= W || y < 0 || y >= H) { out = cell; break; }
            int c2 = y * W + x;
            if (g[c2] == 'x') { out = cell; break; }
            cur = c2 * 4 + e;
        }
        for (size_t i = 0; i < path.size(); ++i) landCell[path[i]] = out;
        ++walk;
    }
}

static vector<char> doneBuf;
static vector<int> bucketHead, entTo, entNxt;

// 边权全为 1 => 用桶队列（Dial）做多源最短路；最短路 <= maxSeed + N - 1
static inline void dijkstra(int *d) {
    int maxSeed = 0;
    for (int v = 0; v < N; ++v)
        if (d[v] < INF && d[v] > maxSeed) maxSeed = d[v];
    if (maxSeed > 4 * N) { // 极端情况回退到堆（防桶过大）
        typedef pair<int, int> P;
        priority_queue<P, vector<P>, greater<P> > pq;
        for (int v = 0; v < N; ++v) if (d[v] < INF) pq.push(P(d[v], v));
        memset(doneBuf.data(), 0, N);
        while (!pq.empty()) {
            P t = pq.top(); pq.pop();
            int du = t.first, u = t.second;
            if (doneBuf[u] || du > d[u]) continue;
            doneBuf[u] = 1;
            const int *lc = &landCell[u * 4];
            int nd = du + 1;
            for (int k = 0; k < 4; ++k) {
                int to = lc[k];
                if (to >= 0 && nd < d[to]) { d[to] = nd; pq.push(P(nd, to)); }
            }
        }
        return;
    }
    int B = maxSeed + N + 2;
    bucketHead.assign(B, -1);
    entTo.clear();
    entNxt.clear();
    entTo.reserve(4 * N + 16);
    entNxt.reserve(4 * N + 16);
    for (int v = 0; v < N; ++v) {
        int dv = d[v];
        if (dv >= INF) continue;
        entNxt.push_back(bucketHead[dv]);
        bucketHead[dv] = (int)entTo.size();
        entTo.push_back(v);
    }
    memset(doneBuf.data(), 0, N);
    for (int cur = 0; cur < B; ++cur) {
        while (bucketHead[cur] != -1) {
            int e = bucketHead[cur];
            bucketHead[cur] = entNxt[e];
            int u = entTo[e];
            if (doneBuf[u] || d[u] != cur) continue;
            doneBuf[u] = 1;
            const int *lc = &landCell[u * 4];
            int nd = cur + 1;
            for (int k = 0; k < 4; ++k) {
                int to = lc[k];
                if (to < 0) continue;
                if (nd < d[to]) {
                    d[to] = nd;
                    entNxt.push_back(bucketHead[nd]);
                    bucketHead[nd] = (int)entTo.size();
                    entTo.push_back(to);
                }
            }
        }
    }
}

int main() {
    if (scanf("%d %d %d", &n, &W, &H) != 3) return 1;
    N = W * H;
    g.assign(N, '.');
    vector<int> pos(n, -1);
    {
        vector<char> buf(W + 16);
        for (int row = 0; row < H; ++row) {
            if (scanf("%s", buf.data()) != 1) { fprintf(stderr, "input EOF\n"); abort(); }
            int len = (int)strlen(buf.data());
            if (len != W) { fprintf(stderr, "bad row len\n"); abort(); }
            for (int x = 0; x < W; ++x) {
                char c = buf[x];
                g[row * W + x] = c;
                if (c >= '1' && c <= '9') {
                    int id = c - '1';
                    if (id < n) pos[id] = row * W + x;
                }
            }
        }
    }
    for (int i = 0; i < n; ++i)
        if (pos[i] < 0) { fprintf(stderr, "missing robot\n"); abort(); }
    if (n == 1) { printf("0\n"); return 0; }

    precompute();
    doneBuf.assign(N, 0);

    vector<int> ivId(n * n, -1);
    int m = 0;
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len - 1 < n; ++l) ivId[l * n + (l + len - 1)] = m++;
    vector<int> dp((size_t)m * (size_t)N, INF);

    for (int i = 0; i < n; ++i) {
        int *cur = &dp[(size_t)ivId[i * n + i] * N];
        cur[pos[i]] = 0;
        dijkstra(cur);
    }

    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            int *cur = &dp[(size_t)ivId[l * n + r] * N];
            for (int k = l; k < r; ++k) {
                const int *a = &dp[(size_t)ivId[l * n + k] * N];
                const int *b = &dp[(size_t)ivId[(k + 1) * n + r] * N];
                for (int v = 0; v < N; ++v) {
                    int s = a[v] + b[v];
                    if (a[v] < INF && b[v] < INF && s < cur[v]) cur[v] = s;
                }
            }
            dijkstra(cur);
        }
    }

    int ans = INF;
    {
        const int *f = &dp[(size_t)ivId[0 * n + (n - 1)] * N];
        for (int v = 0; v < N; ++v) if (f[v] < ans) ans = f[v];
    }
    if (ans >= INF) printf("-1\n");
    else printf("%d\n", ans);
    return 0;
}
