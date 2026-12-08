// UOJ #559 【NOI2020】命运
// 标准 IO（附件只有样例 .in/.ans，无 .h + grader.cpp）
// 做法：按深度分段常值 DP，小并大合并；f[u][d] 的游程表示。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

static const long long MOD = 998244353;

namespace fastio {
static const int BUFSZ = 1 << 20;
static char buf[BUFSZ];
static int bl = 0, bp = 0;
inline int gc() {
    if (bp == bl) {
        bl = (int)fread(buf, 1, BUFSZ, stdin);
        bp = 0;
        if (bl <= 0) return -1;
    }
    return (unsigned char)buf[bp++];
}
inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? (int)(-v) : (int)v;
    return true;
}
} // namespace fastio

using namespace fastio;

// ---------- 分段常值数组 ----------
// 覆盖区间 [0, maxd]；K[0]=0；第 i 段为 [K[i], K[i+1])（最后一段到 maxd），值 S[i]。
struct Arr {
    std::vector<int> K;
    std::vector<long long> S;
};

static inline long long vat(const Arr &a, int d) {
    // a 覆盖 [0,maxd]，d 在其内
    int j = (int)(std::upper_bound(a.K.begin(), a.K.end(), d) - a.K.begin()) - 1;
    return a.S[j];
}

// 把 src（覆盖 [0,maxd+1]）截断到 [0,maxd] 并整体加 c，写入 dst
static void cutAdd(const Arr &src, long long c, int maxd, Arr &dst) {
    dst.K.assign(src.K.begin(), src.K.end());
    dst.S.assign(src.S.begin(), src.S.end());
    while (dst.K.size() > 1 && dst.K.back() > maxd) {
        dst.K.pop_back();
        dst.S.pop_back();
    }
    for (size_t i = 0; i < dst.S.size(); ++i) {
        long long v = dst.S[i] + c;
        if (v >= MOD) v -= MOD;
        dst.S[i] = v;
    }
}

// dst = A * (B + cb)，全部截断在 [0,maxd]；A、B 均非空
static void mulMerge(const Arr &A, const Arr &B, long long cb, int maxd, Arr &dst) {
    dst.K.clear();
    dst.S.clear();
    dst.K.reserve(A.K.size() + B.K.size());
    dst.S.reserve(A.S.size() + B.S.size());
    int i = 0, j = 0, d = 0;
    int na = (int)A.K.size(), nb = (int)B.K.size();
    while (d <= maxd) {
        long long vb = B.S[j] + cb;
        if (vb >= MOD) vb -= MOD;
        long long nv = A.S[i] * vb % MOD;
        int nda = (i + 1 < na) ? A.K[i + 1] : maxd + 1;
        int ndb = (j + 1 < nb) ? B.K[j + 1] : maxd + 2;
        int nd = std::min(nda, ndb);
        if (nd > maxd + 1) nd = maxd + 1;
        if (dst.K.empty()) { dst.K.push_back(0); dst.S.push_back(nv); }
        else if (dst.S.back() != nv) { dst.K.push_back(d); dst.S.push_back(nv); }
        if (nd <= d) { // 保底推进
            nd = d + 1;
        }
        d = nd;
        while (i + 1 < na && A.K[i + 1] <= d) ++i;
        while (j + 1 < nb && B.K[j + 1] <= d) ++j;
    }
}

// 把 [0,r] 置 0（r<0 表示不处理）；原地 erase 避免重新分配
static void clearPrefix(Arr &a, int r, int maxd) {
    if (r < 0) return;
    if (r >= maxd) {
        a.K.assign(1, 0);
        a.S.assign(1, 0);
        return;
    }
    int j = (int)(std::upper_bound(a.K.begin(), a.K.end(), r) - a.K.begin());
    long long v = a.S[j - 1];
    a.K.erase(a.K.begin(), a.K.begin() + j);
    a.S.erase(a.S.begin(), a.S.begin() + j);
    if (a.K.empty() || a.K[0] != r + 1) { a.K.insert(a.K.begin(), r + 1); a.S.insert(a.S.begin(), v); }
    a.K.insert(a.K.begin(), 0);
    a.S.insert(a.S.begin(), 0);
}

int main() {
    int n;
    if (!readInt(n)) return 0;

    std::vector<int> eu, ev;
    std::vector<int> deg(n + 1, 0);
    if (n > 1) { eu.resize(n - 1); ev.resize(n - 1); }
    for (int i = 0; i + 1 < n; ++i) {
        int x, y;
        readInt(x); readInt(y);
        eu[i] = x; ev[i] = y;
        ++deg[x]; ++deg[y];
    }
    std::vector<int> start(n + 2, 0);
    for (int i = 1; i <= n; ++i) start[i + 1] = start[i] + deg[i];
    std::vector<int> adj(2 * (size_t)(n > 1 ? n - 1 : 0));
    {
        std::vector<int> pos(n + 1);
        for (int i = 1; i <= n; ++i) pos[i] = start[i];
        for (int i = 0; i + 1 < n; ++i) {
            adj[pos[eu[i]]++] = ev[i];
            adj[pos[ev[i]]++] = eu[i];
        }
    }

    // BFS 建树
    std::vector<int> par(n + 1, 0), dep(n + 1, 0), ord;
    ord.reserve(n);
    std::vector<char> vis(n + 1, 0);
    std::vector<int> q(n);
    int qh = 0, qt = 0;
    q[qt++] = 1;
    vis[1] = 1;
    while (qh < qt) {
        int u = q[qh++];
        ord.push_back(u);
        for (int e = start[u]; e < start[u + 1]; ++e) {
            int w = adj[e];
            if (!vis[w]) {
                vis[w] = 1;
                par[w] = u;
                dep[w] = dep[u] + 1;
                q[qt++] = w;
            }
        }
    }

    // 约束：对每个 b 只保留最浅的 u
    std::vector<int> req(n + 1, -1);
    int m = 0;
    if (readInt(m)) {
        for (int t = 0; t < m; ++t) {
            int u, v;
            if (!readInt(u)) break;
            readInt(v);
            int du = dep[u];
            // 对同一个 b，a 越深条件越强（可用的边集越小），取 max
            if (du > req[v]) req[v] = du;
        }
    }

    std::vector<Arr> f(n + 1);
    std::vector<long long> cv(n + 1, 0);

    for (int idx = n - 1; idx >= 0; --idx) {
        int u = ord[idx];
        int maxd = dep[u];
        Arr &cur = f[u];
        int first = -1, nchild = 0;
        for (int e = start[u]; e < start[u + 1]; ++e) {
            int w = adj[e];
            if (par[w] == u) { if (first < 0) { cur.K.assign(1, 0); cur.S.assign(1, 1); first = w; } ++nchild; }
        }
        if (first < 0) {
            // 叶子：d > req[u] 时为 1
            int r = req[u];
            if (r < 0) { cur.K.assign(1, 0); cur.S.assign(1, 1); }
            else if (r >= maxd) { cur.K.assign(1, 0); cur.S.assign(1, 0); }
            else { cur.K.assign({0, r + 1}); cur.S.assign({0, 1}); }
        } else {
            // 第一个孩子：若为独子则就地转换，省一次复制
            int v = first;
            long long c = f[v].S.back();
            cv[v] = c;
            if (nchild == 1) {
                while (f[v].K.size() > 1 && f[v].K.back() > maxd) { f[v].K.pop_back(); f[v].S.pop_back(); }
                for (size_t t = 0; t < f[v].S.size(); ++t) { long long x = f[v].S[t] + c; if (x >= MOD) x -= MOD; f[v].S[t] = x; }
                cur.K.swap(f[v].K); cur.S.swap(f[v].S);
            } else {
                cutAdd(f[v], c, maxd, cur);
            }
            { Arr tmp; tmp.K.swap(f[v].K); tmp.S.swap(f[v].S); } // 释放
            for (int e = start[u]; e < start[u + 1]; ++e) {
                int w = adj[e];
                if (par[w] != u || w == first) continue;
                long long cw = f[w].S.back();
                cv[w] = cw;
                Arr tmp;
                mulMerge(cur, f[w], cw, maxd, tmp);
                cur.K.swap(tmp.K);
                cur.S.swap(tmp.S);
                { Arr g; g.K.swap(f[w].K); g.S.swap(f[w].S); } // 释放
            }
        }
        clearPrefix(cur, req[u], maxd);
    }

    long long ans = f[1].S.empty() ? 0 : f[1].S[0];
    printf("%lld\n", ans % MOD);
    return 0;
}
