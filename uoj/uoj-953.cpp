// UOJ #953 / 统一省选2025《追忆》
// 传统题（stdin/stdout，无 grader、无 SPJ）。
// 做法：维护 a[]、b[]，每个 3 操作从 x 出发在 DAG 上做一次迭代 DFS，
// 统计 a[y]∈[l,r] 的可达点里 b[y] 的最大值。
// 复杂度：O(q*(n+m))，仅在 n,q ≤ 2000 的子任务（测试点 1~5）内可过。
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

const int BUFSZ = 1 << 16;
char ibuf[BUFSZ];
int ipos = 0, ilen = 0;

inline int getChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

inline bool readInt(int &out) {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = getChar();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = getChar();
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getChar();
    }
    out = neg ? -v : v;
    return true;
}

}  // namespace

int main() {
    int cid = 0, T = 0;
    if (!readInt(cid)) return 0;
    if (!readInt(T)) return 0;

    std::vector<int> a, b, start, adj, vis, stk, out;
    for (int tc = 0; tc < T; ++tc) {
        int n = 0, m = 0, q = 0;
        if (!readInt(n)) break;
        readInt(m);
        readInt(q);

        std::vector<int> eu(m), ev(m), cnt(n + 2, 0);
        for (int i = 0; i < m; ++i) {
            readInt(eu[i]);
            readInt(ev[i]);
            ++cnt[eu[i]];
        }

        // CSR：start[v] .. start[v+1]-1 是 v 的出边
        start.assign(n + 2, 0);
        for (int v = 1; v <= n; ++v) start[v + 1] = start[v] + cnt[v];
        std::vector<int> pos(start.begin(), start.begin() + (n + 2));
        adj.assign(m > 0 ? m : 1, 0);
        for (int i = 0; i < m; ++i) adj[pos[eu[i]]++] = ev[i];

        a.assign(n + 1, 0);
        b.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) readInt(a[i]);
        for (int i = 1; i <= n; ++i) readInt(b[i]);

        vis.assign(n + 1, 0);
        stk.assign(n + 1, 0);
        int stamp = 0;
        out.clear();

        for (int qi = 0; qi < q; ++qi) {
            int o = 0, x = 0;
            readInt(o);
            readInt(x);
            if (o == 1) {
                int y = 0;
                readInt(y);
                int t = a[x];
                a[x] = a[y];
                a[y] = t;
            } else if (o == 2) {
                int y = 0;
                readInt(y);
                int t = b[x];
                b[x] = b[y];
                b[y] = t;
            } else {
                int l = 0, r = 0;
                readInt(l);
                readInt(r);
                ++stamp;
                int top = 0, best = 0;
                stk[top++] = x;
                vis[x] = stamp;
                while (top > 0) {
                    int u = stk[--top];
                    int au = a[u];
                    if (au >= l && au <= r && b[u] > best) best = b[u];
                    for (int e = start[u]; e < start[u + 1]; ++e) {
                        int v = adj[e];
                        if (vis[v] != stamp) {
                            vis[v] = stamp;
                            stk[top++] = v;
                        }
                    }
                }
                out.push_back(best);
            }
        }

        for (size_t i = 0; i < out.size(); ++i) printf("%d\n", out[i]);
    }
    return 0;
}
