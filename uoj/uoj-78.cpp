// UOJ #78 二分图最大匹配
// 做法：Hopcroft-Karp（BFS 分层 + DFS 多路增广），复杂度 O(m * sqrt(V))
// 输入: n_l n_r m; 随后 m 行 "v u"（v 是男生/左部, u 是女生/右部, 保证无重边）
// 输出: 第一行为最大匹配数; 第二行 n_l 个整数, 第 v 个为 v 号男生的配偶编号, 无配偶输出 0
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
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

static const int INF = 0x3f3f3f3f;

static int nl, nr, m;
static std::vector<int> start, adj;   // CSR: adj[start[v] .. start[v+1]) 是 v 的右部邻居
static std::vector<int> matchL, matchR, dist, distR, ptr;

static bool bfs() {
    static std::vector<int> q;
    q.clear();
    for (int v = 1; v <= nl; ++v) {
        if (matchL[v] == 0) { dist[v] = 0; q.push_back(v); }
        else dist[v] = INF;
    }
    for (int u = 1; u <= nr; ++u) distR[u] = INF;
    bool found = false;
    for (size_t h = 0; h < q.size(); ++h) {
        int v = q[h];
        for (int k = start[v]; k < start[v + 1]; ++k) {
            int u = adj[k];
            if (distR[u] != INF) continue;
            distR[u] = dist[v] + 1;
            if (matchR[u] == 0) {
                found = true;
            } else {
                int w = matchR[u];
                if (dist[w] == INF) { dist[w] = distR[u]; q.push_back(w); }
            }
        }
    }
    return found;
}

// 沿层次图做增广。关键：层次判据必须落在"左点"上
// （右点层级 matchR 变化后会失效，导致回溯成环/无限递归）
static bool dfs(int v) {
    for (int &k = ptr[v]; k < start[v + 1]; ++k) {
        int u = adj[k];
        if (matchR[u] != 0 && dist[matchR[u]] != dist[v] + 1) continue;
        if (matchR[u] == 0 || dfs(matchR[u])) {
            matchL[v] = u;
            matchR[u] = v;
            return true;
        }
    }
    dist[v] = INF; // 该点本阶段已无用
    return false;
}

int main() {
    if (!io::readInt(nl)) return 0;
    io::readInt(nr);
    io::readInt(m);
    if (nl < 0) nl = 0;
    if (nr < 0) nr = 0;
    if (m < 0) m = 0;

    std::vector<int> eu((size_t)m), ev((size_t)m);
    std::vector<int> cnt((size_t)nl + 2, 0);
    for (int i = 0; i < m; ++i) {
        int v, u;
        if (!io::readInt(v)) { m = i; break; }
        io::readInt(u);
        eu[i] = v;
        ev[i] = u;
        if (v >= 1 && v <= nl && u >= 1 && u <= nr) ++cnt[v];
        else { eu[i] = 0; } // 越界输入（题面保证不会出现）直接忽略
    }
    start.assign((size_t)nl + 2, 0);
    for (int v = 1; v <= nl; ++v) start[v + 1] = start[v] + cnt[v];
    adj.assign((size_t)start[nl + 1], 0);
    {
        std::vector<int> cur(start.begin(), start.end());
        for (int i = 0; i < m; ++i)
            if (eu[i] != 0) adj[cur[eu[i]]++] = ev[i];
    }
    std::vector<int>().swap(cnt);
    std::vector<int>().swap(ev);
    std::vector<int>().swap(eu);

    matchL.assign((size_t)nl + 1, 0);
    matchR.assign((size_t)nr + 1, 0);
    dist.assign((size_t)nl + 1, INF);
    distR.assign((size_t)nr + 1, INF);
    ptr.assign((size_t)nl + 1, 0);

    int matching = 0;
    while (bfs()) {
        for (int v = 1; v <= nl; ++v) ptr[v] = start[v];
        for (int v = 1; v <= nl; ++v)
            if (matchL[v] == 0 && dfs(v)) ++matching;
    }

    // 输出
    std::string out;
    out.reserve(8 * (size_t)(nl + 2));
    {
        char tmp[16];
        int t = std::snprintf(tmp, sizeof(tmp), "%d\n", matching);
        out.append(tmp, (size_t)t);
    }
    for (int v = 1; v <= nl; ++v) {
        char tmp[16];
        int t = std::snprintf(tmp, sizeof(tmp), "%d", matchL[v]);
        out.append(tmp, (size_t)t);
        out.push_back(v == nl ? '\n' : ' ');
    }
    if (nl == 0) out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
