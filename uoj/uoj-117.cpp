// UOJ #117 欧拉回路
// 做法: Hierholzer（非递归，避免 m=2e5 时爆栈）
//   t=1 无向: 判 (a) 所有非孤立点连通 (b) 所有点度数为偶
//   t=2 有向: 判 (a) 忽略方向后所有非孤立点连通 (b) 所有点入度 == 出度
//   自环: 无向自环对称加两次度数（贡献 2，不破坏奇偶性）；有向自环贡献 1 入 1 出
// 输出: 无向输出带符号的边编号（+ 表示沿读入方向 v->u，- 表示 u->v）；有向输出边编号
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

// 迭代式并查集，用于"非孤立点是否连通"
struct DSU {
    std::vector<int> p;
    void init(int n) { p.resize((size_t)n + 1); for (int i = 0; i <= n; ++i) p[i] = i; }
    int find(int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    void uni(int a, int b) {
        a = find(a); b = find(b);
        if (a != b) p[a] = b;
    }
};

int main() {
    int t;
    if (!io::readInt(t)) return 0;
    int n, m;
    io::readInt(n);
    io::readInt(m);
    if (n < 0) n = 0;
    if (m < 0) m = 0;

    std::vector<int> ea((size_t)m + 1), eb((size_t)m + 1);
    std::vector<int> deg((size_t)n + 1, 0), indeg((size_t)n + 1, 0), outdeg((size_t)n + 1, 0);
    for (int i = 1; i <= m; ++i) {
        int a, b;
        if (!io::readInt(a)) { m = i - 1; break; }
        io::readInt(b);
        ea[i] = a;
        eb[i] = b;
        if (t == 1) {
            ++deg[a];
            ++deg[b];      // 自环 a==b 时这里自然 +2
        } else {
            ++outdeg[a];
            ++indeg[b];    // 自环 a==b 时入出各 +1
        }
    }

    // ---- 可行性判定 ----
    const char *NO = "NO\n";
    if (m > 0) {
        DSU dsu;
        dsu.init(n);
        int base = 0;   // 第一个非孤立点
        for (int i = 1; i <= m; ++i) {
            dsu.uni(ea[i], eb[i]);
            if (base == 0) base = ea[i];
        }
        if (base != 0) {
            int r = dsu.find(base);
            for (int i = 1; i <= m; ++i)
                if (dsu.find(ea[i]) != r) { fwrite(NO, 1, 3, stdout); return 0; }
        }
        if (t == 1) {
            for (int v = 1; v <= n; ++v)
                if (deg[v] & 1) { fwrite(NO, 1, 3, stdout); return 0; }
        } else {
            for (int v = 1; v <= n; ++v)
                if (indeg[v] != outdeg[v]) { fwrite(NO, 1, 3, stdout); return 0; }
        }
    }

    // ---- Hierholzer ----
    // CSR 邻接表: 每条边在无向图里存两次, 有向图里存一次
    std::vector<int> start((size_t)n + 2, 0);
    if (t == 1) {
        for (int i = 1; i <= m; ++i) { ++start[ea[i] + 1]; ++start[eb[i] + 1]; }
    } else {
        for (int i = 1; i <= m; ++i) ++start[ea[i] + 1];
    }
    for (int v = 1; v <= n; ++v) start[v + 1] += start[v];
    std::vector<int> to((size_t)(t == 1 ? 2 * m : m)), eid((size_t)(t == 1 ? 2 * m : m));
    {
        std::vector<int> cur(start.begin(), start.end());
        for (int i = 1; i <= m; ++i) {
            if (t == 1) {
                to[cur[ea[i]]] = eb[i]; eid[cur[ea[i]]++] = i;
                to[cur[eb[i]]] = ea[i]; eid[cur[eb[i]]++] = i;
            } else {
                to[cur[ea[i]]] = eb[i]; eid[cur[ea[i]]++] = i;
            }
        }
    }

    std::vector<char> used((size_t)m + 1, 0);
    std::vector<int> ptr(start.begin(), start.begin() + (size_t)n + 2);
    // ans 存每条边的带符号编号（无向）/ 编号（有向），由弹出顺序逆序得到
    std::vector<int> ans;
    ans.reserve((size_t)m + 1);
    std::vector<int> sv;    // 顶点栈
    std::vector<int> se;    // 入边带符号；起点为 0
    sv.reserve((size_t)m + 1);
    se.reserve((size_t)m + 1);

    for (int s = 1; s <= n; ++s) {
        int d = (t == 1) ? deg[s] : outdeg[s];
        if (d == 0) continue;
        sv.push_back(s);
        se.push_back(0);
        while (!sv.empty()) {
            int v = sv.back();
            int &k = ptr[v];
            int hi = start[v + 1];
            while (k < hi && used[eid[k]]) ++k;
            if (k < hi) {
                int e = eid[k];
                int w = to[k];
                used[e] = 1;        // 不做 k++，回退时 while 会跳过它
                int sign;
                if (t == 1) sign = (ea[e] == v) ? e : -e;
                else sign = e;
                sv.push_back(w);
                se.push_back(sign);
            } else {
                ans.push_back(se.back());
                sv.pop_back();
                se.pop_back();
            }
        }
        break;   // 只要一个连通块（可行性已保证非孤立点全连通）
    }
    // ans 里含起点占位的 0（逆序后位于末尾），过滤掉
    std::vector<int> seq;
    seq.reserve((size_t)m + 1);
    for (size_t i = ans.size(); i-- > 0;) {
        if (ans[i] != 0) seq.push_back(ans[i]);
    }

    // ---- 输出 ----
    std::string out;
    out.reserve((size_t)m * 12 + 8);
    out += "YES\n";
    {
        char tmp[16];
        for (size_t i = 0; i < seq.size(); ++i) {
            int used_ = std::snprintf(tmp, sizeof(tmp), "%d", seq[i]);
            out.append(tmp, (size_t)used_);
            out.push_back(i + 1 == seq.size() ? '\n' : ' ');
        }
        if (seq.empty()) out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
