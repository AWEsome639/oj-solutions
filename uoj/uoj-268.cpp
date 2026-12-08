// UOJ #268 【清华集训2016】数据交互
// 模型（已与真值器逐步对拍）：ans = max_{路径 P} ( Σ_{z∈P} g(z) − Σ_{e∈P} x(e) )
//   g(z)=经过节点 z 的活跃请求权值和；x(e)=经过边 e 的活跃请求权值和
// 树形 DP：down(z)=g(z)+max(0, max_c(down(c)−x(z,c)))，ans=max_z(g(z)+b1(z)+b2(z))
// 复杂度：每事件 O(n + 路径长) —— 正确但对 1e5 满规模会超时（未做动态树 DP，见 md）
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

namespace io {
static const int BUF = 1 << 22;
static char ib[BUF]; static int ip = 0, il = 0;
static inline int gc() {
    if (ip == il) { il = (int)fread(ib, 1, BUF, stdin); ip = 0; if (il <= 0) return -1; }
    return ib[ip++];
}
static inline bool readInt(long long &out) {
    int c = gc(); while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false; if (c == '-') { neg = true; c = gc(); }
    long long v = 0; while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v; return true;
}
static char ob[BUF]; static int op = 0;
static inline void flush() { if (op) { fwrite(ob, 1, op, stdout); op = 0; } }
static inline void writeLL(long long v) {
    if (op + 24 > BUF) flush();
    if (v == 0) { ob[op++] = '0'; ob[op++] = '\n'; return; }
    char tmp[24]; int t = 0; while (v) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
    while (t) ob[op++] = tmp[--t];
    ob[op++] = '\n';
}
} // namespace io

static const int MAXN = 100005;
static vector<int> adj[MAXN];
static int par_[MAXN], dep_[MAXN], ord_[MAXN], oc = 0;

static void dfsIter(int n) {           // 迭代化 DFS（后序：子先于父），避免深链爆栈
    (void)n;
    static int stk[MAXN], it[MAXN];
    int top = 0; stk[top] = 1; it[top] = 0; par_[1] = 0; dep_[1] = 1; oc = 0;
    while (top >= 0) {
        int u = stk[top];
        if (it[top] < (int)adj[u].size()) {
            int v = adj[u][it[top]++];
            if (v == par_[u]) continue;
            par_[v] = u; dep_[v] = dep_[u] + 1;
            ++top; stk[top] = v; it[top] = 0;
        } else { ord_[oc++] = u; --top; }
    }
}

int main() {
    long long n_, m_;
    if (!io::readInt(n_) || !io::readInt(m_)) return 0;
    if (n_ < 1 || n_ > 100000 || m_ < 1 || m_ > 100000) { fflush(stdout); abort(); } // 超限护栏
    int n = (int)n_, m = (int)m_;
    for (int i = 0; i < n - 1; ++i) {
        long long u, v; if (!io::readInt(u) || !io::readInt(v)) abort();
        if (u < 1 || u > n || v < 1 || v > n) abort();                              // 越界护栏
        adj[(int)u].push_back((int)v); adj[(int)v].push_back((int)u);
    }
    dfsIter(n);

    static long long g[MAXN], x[MAXN];          // x[z] = 边 (z,par[z]) 的覆盖权值
    static int ru[MAXN], rv[MAXN], reqAt[MAXN]; // 时刻 -> 请求 id
    static long long rw[MAXN];
    static char alive[MAXN];
    memset(reqAt, 0xff, sizeof(reqAt));

    static long long down[MAXN], b1[MAXN], b2[MAXN];
    int nr = 0;
    for (int i = 1; i <= m; ++i) {
        int c = io::gc();
        while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = io::gc();
        if (c == -1) abort();
        if (c == '+') {
            long long u_, v_, w_; if (!io::readInt(u_) || !io::readInt(v_) || !io::readInt(w_)) abort();
            if (u_ < 1 || u_ > n || v_ < 1 || v_ > n || w_ < 0) abort();            // 越界/负权护栏
            int u = (int)u_, v = (int)v_; long long w = w_;
            ru[nr] = u; rv[nr] = v; rw[nr] = w; alive[nr] = 1; reqAt[i] = nr; ++nr;
            int a = u, b = v;                                                       // 路径加 w（增量）
            while (dep_[a] > dep_[b]) { g[a] += w; x[a] += w; a = par_[a]; }
            while (dep_[b] > dep_[a]) { g[b] += w; x[b] += w; b = par_[b]; }
            while (a != b) { g[a] += w; x[a] += w; g[b] += w; x[b] += w; a = par_[a]; b = par_[b]; }
            g[a] += w;                                                              // LCA 顶点
        } else {
            long long t_; if (!io::readInt(t_)) abort();
            if (t_ < 1 || t_ >= i) abort();                                          // 「- t」必须指向已发生时刻
            int t = (int)t_;
            int id = reqAt[t];
            if (id < 0 || !alive[id]) abort();                                       // 输入合法性护栏
            alive[id] = 0;
            long long w = -rw[id]; int a = ru[id], b = rv[id];
            while (dep_[a] > dep_[b]) { g[a] += w; x[a] += w; a = par_[a]; }
            while (dep_[b] > dep_[a]) { g[b] += w; x[b] += w; b = par_[b]; }
            while (a != b) { g[a] += w; x[a] += w; g[b] += w; x[b] += w; a = par_[a]; b = par_[b]; }
            g[a] += w;
        }
        for (int k = 0; k < n; ++k) {                         // 后序：子先于父做 DP
            int z = ord_[k]; long long m1 = 0, m2 = 0;
            for (size_t j = 0; j < adj[z].size(); ++j) {
                int ch = adj[z][j]; if (ch == par_[z]) continue;
                long long val = down[ch] - x[ch];
                if (val > m1) { m2 = m1; m1 = val; } else if (val > m2) m2 = val;
            }
            down[z] = g[z] + m1; b1[z] = m1; b2[z] = m2;
        }
        long long ans = 0;
        for (int z = 1; z <= n; ++z) { long long cand = g[z] + b1[z] + b2[z]; if (cand > ans) ans = cand; }
        io::writeLL(ans);
    }
    io::flush();
    return 0;
}
