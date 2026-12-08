// UOJ #622 单源最短路径
// 题面确认: 边权非负 (0 <= w_i <= 1e9), 有向图, 可能有重边与自环 -> 普通堆优化 Dijkstra
// 规模 n<=3e5, m<=1e6, 最短路可达 3e5*1e9=3e14 -> 必须 long long
// 输出: n 个整数, 不可达输出 -1
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <string>

namespace io {
static const int BUFS = 1 << 16;
static char buf[BUFS];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}
} // namespace io

typedef long long ll;
static const ll INFLL = 0x3f3f3f3f3f3f3f3fLL;

int main() {
    int n, m, S;
    if (!io::readInt(n)) return 0;
    io::readInt(m);
    io::readInt(S);
    if (n <= 0) { std::printf("\n"); return 0; }
    if (m < 0) m = 0;
    if (S < 1 || S > n) {                     // 题面保证 S 在 [1,n]，这里只做防御
        std::string bad;
        for (int v = 1; v <= n; ++v) { bad += "-1"; bad.push_back(v == n ? '\n' : ' '); }
        fwrite(bad.data(), 1, bad.size(), stdout);
        return 0;
    }

    // 前向星
    std::vector<int> head((size_t)n + 1, -1);
    std::vector<int> nxt((size_t)m), eu((size_t)m), ev((size_t)m), ew((size_t)m);
    int cnt = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        if (!io::readInt(u)) break;
        io::readInt(v);
        io::readInt(w);
        if (u < 1 || u > n || v < 1 || v > n) continue;   // 题面保证不会越界
        eu[cnt] = u; ev[cnt] = v; ew[cnt] = w;
        nxt[cnt] = head[u];
        head[u] = cnt;
        ++cnt;
    }

    std::vector<ll> dist((size_t)n + 1, INFLL);
    typedef std::pair<ll, int> P;
    std::priority_queue<P, std::vector<P>, std::greater<P> > pq;
    dist[S] = 0;
    pq.push(P(0, S));
    while (!pq.empty()) {
        P top = pq.top();
        pq.pop();
        int u = top.second;
        if (top.first != dist[u]) continue;    // 惰性删除
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = ev[e];
            ll nd = dist[u] + (ll)ew[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(P(nd, v));
            }
        }
    }

    std::string out;
    out.reserve((size_t)n * 16 + 8);
    {
        char tmp[24];
        for (int v = 1; v <= n; ++v) {
            ll d = (dist[v] == INFLL) ? -1 : dist[v];
            int k = std::snprintf(tmp, sizeof(tmp), "%lld", d);
            out.append(tmp, (size_t)k);
            out.push_back(v == n ? '\n' : ' ');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    (void)ev; (void)eu;
    return 0;
}
