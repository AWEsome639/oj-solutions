// LOJ-127 最大流 加强版
// n ≤ 1200, m ≤ 120000, c ≤ 2^31-1，答案 ≤ 2^31-1，时限 1.5s。
// 做法：HLPP（最高标号预流推进 + gap 优化），可过加强数据。
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

static const int N = 1215;
static const int M = 120015;
static const int INFH = 0x3f3f3f3f;

struct Edge {
    int to, nxt;
    long long cap;
};
static Edge e[(M << 1) + 10];
static int head[N], ecnt = 1;
static int n, m, s, t;
static int h[N], gap[N << 1], cur[N];
static long long ex[N];
static bool inq[N];
static vector<int> bk[(N << 1) + 4];
static int maxh;

static inline void addEdge(int u, int v, long long c) {
    e[++ecnt].to = v; e[ecnt].cap = c; e[ecnt].nxt = head[u]; head[u] = ecnt;
    e[++ecnt].to = u; e[ecnt].cap = 0; e[ecnt].nxt = head[v]; head[v] = ecnt;
}

static void bfs() {
    memset(h, 0x3f, sizeof(h));
    static int q[N];
    int qh = 0, qt = 0;
    h[t] = 0;
    q[qt++] = t;
    while (qh < qt) {
        int u = q[qh++];
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            if (e[i ^ 1].cap > 0 && h[v] == INFH) {
                h[v] = h[u] + 1;
                q[qt++] = v;
            }
        }
    }
}

static inline void enq(int v) {
    if (v != s && v != t && !inq[v] && ex[v] > 0 && h[v] <= n) {
        inq[v] = true;
        bk[h[v]].push_back(v);
        if (h[v] > maxh) maxh = h[v];
    }
}

static long long hlpp() {
    if (s == t) return 0;
    bfs();
    if (h[s] == INFH) return 0;            // 不连通
    h[s] = n;
    memset(gap, 0, sizeof(gap));
    for (int i = 1; i <= n; i++) {
        if (h[i] == INFH) h[i] = n + 1;     // 不可达：视为死点
        cur[i] = head[i];
        if (h[i] <= n) gap[h[i]]++;
    }
    maxh = 0;

    // 源点所有出边一次性饱和推出
    for (int i = head[s]; i; i = e[i].nxt) {
        long long c = e[i].cap;
        if (c > 0) {
            int v = e[i].to;
            e[i].cap = 0;
            e[i ^ 1].cap += c;
            ex[v] += c;
            enq(v);
        }
    }

    while (maxh >= 0) {
        if (bk[maxh].empty()) { --maxh; continue; }
        int u = bk[maxh].back();
        bk[maxh].pop_back();
        if (h[u] != maxh || ex[u] <= 0) continue;   // 过期条目
        inq[u] = false;

        while (ex[u] > 0) {
            int i = cur[u];
            while (i && (e[i].cap <= 0 || h[u] != h[e[i].to] + 1)) i = e[i].nxt;
            if (i) {
                int v = e[i].to;
                long long d = ex[u] < e[i].cap ? ex[u] : e[i].cap;
                e[i].cap -= d;
                e[i ^ 1].cap += d;
                ex[u] -= d;
                ex[v] += d;
                cur[u] = i;
                enq(v);
            } else {
                // 重标号
                int old = h[u];
                int mn = INFH;
                for (int j = head[u]; j; j = e[j].nxt)
                    if (e[j].cap > 0 && h[e[j].to] < mn) mn = h[e[j].to];
                int nh = (mn == INFH) ? (n + 1) : (mn + 1);
                if (nh > n + 1) nh = n + 1;
                if (--gap[old] == 0) {
                    // gap 优化：old 层空了，高于 old 的点再也到不了 t
                    for (int v = 1; v <= n; v++)
                        if (v != s && v != t && h[v] > old && h[v] <= n) {
                            gap[h[v]]--;
                            h[v] = n + 1;
                            gap[n + 1]++;
                            inq[v] = false;
                        }
                }
                h[u] = nh;
                gap[nh]++;
                cur[u] = head[u];
                if (nh > maxh && nh <= n) maxh = nh;
                if (nh > n) break;              // 到不了汇点，放弃其超额流
            }
        }
        if (ex[u] > 0 && h[u] <= n && !inq[u]) enq(u);
    }
    return ex[t];
}

// ---- 快速读入 ----
static char buf[1 << 22];
static int bufLen = 0, bufPos = 0;
static inline int gc() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}
static bool readInt(long long& x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (neg) x = -x;
    return true;
}

int main() {
    long long tmp;
    if (!readInt(tmp)) return 0; n = (int)tmp;
    if (!readInt(tmp)) return 0; m = (int)tmp;
    if (!readInt(tmp)) return 0; s = (int)tmp;
    if (!readInt(tmp)) return 0; t = (int)tmp;
    for (int i = 0; i < m; i++) {
        long long u, v, c;
        if (!readInt(u)) break;
        readInt(v);
        readInt(c);
        addEdge((int)u, (int)v, c);
    }
    printf("%lld\n", hlpp());
    return 0;
}
