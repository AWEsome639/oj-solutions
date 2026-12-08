// UOJ #168 【UR #11】元旦老人与丛林
// 判定无向（含重边/自环）图能否把边集划分为两个森林，即 arboricity <= 2。
//
// Nash-Williams 定理：G 可分解为 2 个森林 <=> 对任意非空 X ⊆ V，e(X) <= 2(|X|-1)。
// 记 g(X) = 2|X| - e(X)，条件即：对一切非空 X 有 g(X) >= 2。
//
// 最小割刻画：加边点结点 en(e)（容量 1），s->en，en->两个端点（INF），每个点 v -> t（容量 2）。
// 割 (S,T) 对应 X = S∩V，割值 = m - e(X) + 2|X| = m + g(X)。
// 于是 min_{X∋v} g(X) 用「强制 v 在 S 侧」（加 s->v 的 INF 弧）的一次最大流求出。
// 注意空集恒给出 g=0，会掩盖 g=1 的违规，故必须逐点强制，不能只跑一次全局流。
//
// 预处理：反复删去当前度数 <= 2 的点（可证明保持答案，且删除点的边可各分一个森林）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

static const int INF = 1000000000;

/* ------------------------------- Dinic ------------------------------- */
struct Dinic {
    int n, ec;
    vector<int> head, to, nxt, cap, level, it, q;

    void init(int n_) {
        n = n_;
        head.assign(n, -1);
        to.clear(); nxt.clear(); cap.clear();
        level.assign(n, 0); it.assign(n, 0); q.assign(n, 0);
        ec = 0;
    }
    inline void addEdge(int u, int v, int c) {
        to.push_back(v); cap.push_back(c); nxt.push_back(head[u]); head[u] = ec++;
        to.push_back(u); cap.push_back(0); nxt.push_back(head[v]); head[v] = ec++;
    }
    bool bfs(int s, int t) {
        for (int i = 0; i < n; i++) level[i] = -1;
        int qh = 0, qt = 0;
        q[qt++] = s; level[s] = 0;
        while (qh < qt) {
            int u = q[qh++];
            for (int i = head[u]; i != -1; i = nxt[i]) {
                int v = to[i];
                if (cap[i] > 0 && level[v] < 0) { level[v] = level[u] + 1; q[qt++] = v; }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = it[u]; i != -1; i = nxt[i]) {
            int v = to[i];
            if (cap[i] > 0 && level[v] == level[u] + 1) {
                int d = dfs(v, t, f < cap[i] ? f : cap[i]);
                if (d > 0) { cap[i] -= d; cap[i ^ 1] += d; return d; }
            }
        }
        return 0;
    }
    // 流值只会是 m+2 或 m+1 一类的小整数；一旦 flow > lim 立即停止
    int maxflow(int s, int t, int lim) {
        int flow = 0;
        while (flow <= lim && bfs(s, t)) {
            for (int i = 0; i < n; i++) it[i] = head[i];
            while (flow <= lim) {
                int f = dfs(s, t, INF);
                if (f == 0) break;
                flow += f;
            }
        }
        return flow;
    }
};

/* ------------------------------ 读入 ------------------------------ */
static vector<int> readAll() {
    vector<int> v;
    int x = 0;
    bool inNum = false;
    int c = getchar();
    while (c != EOF) {
        if (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); inNum = true; }
        else { if (inNum) { v.push_back(x); x = 0; inNum = false; } }
        c = getchar();
    }
    if (inNum) v.push_back(x);
    return v;
}

int main() {
    vector<int> data = readAll();
    if (data.size() < 2) return 0;
    int n = data[0];
    long long m = data[1];
    if (m < 0 || n < 0) { printf("No\n"); return 0; }
    if ((long long)data.size() < 2 + 2 * m) return 0;   // 输入不完整

    vector<int> eu((size_t)m), ev((size_t)m);
    bool bad = false;
    for (long long i = 0; i < m; i++) {
        int u = data[(size_t)(2 + 2 * i)], v = data[(size_t)(3 + 2 * i)];
        if (u < 1 || u > n || v < 1 || v > n) { bad = true; }  // 题面保证 1<=u,v<=n
        eu[(size_t)i] = u - 1; ev[(size_t)i] = v - 1;
        if (u == v) bad = true;               // 自环：该边必落在某个森林里成环 => No
    }
    if (bad) { printf("No\n"); return 0; }
    if (m == 0) { printf("Yes\n"); return 0; }
    if (m > 2LL * n - 2) { printf("No\n"); return 0; }   // X = V 已经不满足

    /* ---- 化简：反复删除当前度数 <= 2 的点 ---- */
    vector<int> deg(n, 0);
    vector<vector<int>> adj(n);
    for (long long i = 0; i < m; i++) {
        adj[eu[(size_t)i]].push_back((int)i);
        adj[ev[(size_t)i]].push_back((int)i);
        deg[eu[(size_t)i]]++; deg[ev[(size_t)i]]++;
    }
    vector<char> alive(n, 1);
    vector<int> stk;
    for (int v = 0; v < n; v++) if (deg[v] <= 2) stk.push_back(v);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        if (!alive[u] || deg[u] > 2) continue;
        alive[u] = 0;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int e = adj[u][k];
            int w = (eu[e] == u) ? ev[e] : eu[e];
            if (!alive[w]) continue;
            if (--deg[w] <= 2) stk.push_back(w);
        }
    }
    vector<int> id(n, -1);
    int nc = 0;
    for (int v = 0; v < n; v++) if (alive[v]) id[v] = nc++;
    if (nc == 0) { printf("Yes\n"); return 0; }

    vector<int> cu, cv;
    vector<int> cdeg(nc, 0);
    for (long long i = 0; i < m; i++) {
        int a = id[eu[(size_t)i]], b = id[ev[(size_t)i]];
        if (a >= 0 && b >= 0) {
            cu.push_back(a); cv.push_back(b);
            cdeg[a]++; cdeg[b]++;
        }
    }
    long long mc = (long long)cu.size();
    if (mc > 2LL * nc - 2) { printf("No\n"); return 0; }

    /* ---- 建网络：点 0..nc-1 为原图点，点 nc+i 为第 i 条边的边点 ---- */
    int S = nc + (int)mc, T = S + 1;
    Dinic din;
    din.init(T + 1);
    for (long long i = 0; i < mc; i++) {
        int en = nc + (int)i;
        din.addEdge(S, en, 1);                 // s -> 边点，容量 1
        din.addEdge(en, cu[(size_t)i], INF);   // 边点 -> 两端点，INF
        din.addEdge(en, cv[(size_t)i], INF);
    }
    for (int v = 0; v < nc; v++) din.addEdge(v, T, 2);   // 点 -> t，容量 2

    vector<int> baseCap = din.cap;
    vector<int> baseHead = din.head;
    int baseEc = din.ec;
    size_t baseSize = din.cap.size();

    // 强制 v 在 S 侧后：mincut = m + min_{X∋v} g(X)；
    // X={v} 给出 g=2 => m+2。若有 X 违规(g<=1) => m+1 或更小。
    long long thr = mc + 2;
    for (int v = 0; v < nc; v++) {
        din.ec = baseEc;
        din.to.resize(baseSize); din.nxt.resize(baseSize); din.cap.resize(baseSize);
        memcpy(din.cap.data(), baseCap.data(), sizeof(int) * baseSize);
        din.head = baseHead;
        din.addEdge(S, v, INF);                       // 强制 v 属于 X
        int f = din.maxflow(S, T, (int)thr);
        if ((long long)f <= mc + 1) { printf("No\n"); return 0; }
    }
    printf("Yes\n");
    return 0;
}
