// LOJ #10085 「一本通 3.3 练习 2」虫洞 Wormholes
// 原题：USACO 2006 Dec. Gold / POJ 3259
// 建模：小路 S-E 用时 T => 无向边，拆成两条有向正权边 (S->E, T), (E->S, T)
//       虫洞 S-E 回到 T 秒前 => 有向负权边 (S->E, -T)
// 判据：能回到出发时刻之前 <=> 图中存在负环（从任一点可达即可）。
//       做法：所有点 dist=0 入队（等价加超级源点），跑 SPFA，
//       若某点最短路经过的边数 >= N 则必有负环。
#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 505;
const int MAXE = 6005;  // 2*2500 条小路有向边 + 200 条虫洞边 + 余量
const int QSIZE = MAXN + 8;

int head[MAXN], nxt[MAXE], to[MAXE], wt[MAXE], ecnt;
int que[QSIZE];
long long dist[MAXN];
int cnt[MAXN];
bool inq[MAXN];

inline void addEdge(int u, int v, int w) {
    to[ecnt] = v;
    wt[ecnt] = w;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
    ++ecnt;
}

// ---- 快速读入（支持负号） ----
const int BUFSZ = 1 << 16;
char ibuf[BUFSZ];
int ipos = 0, ilen = 0;

inline int readChar() {
    if (ipos == ilen) {
        ilen = static_cast<int>(fread(ibuf, 1, BUFSZ, stdin));
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return ibuf[ipos++];
}

inline bool readInt(int &out) {
    int c = readChar();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = readChar();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = readChar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    out = neg ? -x : x;
    return true;
}

bool hasNegativeCycle(int n) {
    int qh = 0, qt = 0;
    for (int i = 1; i <= n; ++i) {
        dist[i] = 0;
        cnt[i] = 0;
        inq[i] = true;
        que[qt++] = i;
        if (qt == QSIZE) qt = 0;
    }
    while (qh != qt) {
        int u = que[qh++];
        if (qh == QSIZE) qh = 0;
        inq[u] = false;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (dist[u] + wt[e] < dist[v]) {
                dist[v] = dist[u] + wt[e];
                cnt[v] = cnt[u] + 1;
                if (cnt[v] >= n) return true;  // 最短路含 >= n 条边 => 负环
                if (!inq[v]) {
                    inq[v] = true;
                    que[qt++] = v;
                    if (qt == QSIZE) qt = 0;
                }
            }
        }
    }
    return false;
}

}  // namespace

int main() {
    int F;
    if (!readInt(F)) return 0;
    static char out[1024];
    int outLen = 0;
    while (F-- > 0) {
        int n, m, w;
        readInt(n);
        readInt(m);
        readInt(w);
        memset(head, -1, sizeof(head));
        ecnt = 0;
        for (int i = 0; i < m; ++i) {
            int s, e, t;
            readInt(s);
            readInt(e);
            readInt(t);
            addEdge(s, e, t);
            addEdge(e, s, t);
        }
        for (int i = 0; i < w; ++i) {
            int s, e, t;
            readInt(s);
            readInt(e);
            readInt(t);
            addEdge(s, e, -t);  // 回到 T 秒前 => 权值 -T
        }
        if (hasNegativeCycle(n)) {
            out[outLen++] = 'Y';
            out[outLen++] = 'E';
            out[outLen++] = 'S';
        } else {
            out[outLen++] = 'N';
            out[outLen++] = 'O';
        }
        out[outLen++] = '\n';
    }
    fwrite(out, 1, static_cast<size_t>(outLen), stdout);
    return 0;
}
