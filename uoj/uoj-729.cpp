// UOJ #729 【JOISC2022】洒水器
// 朴素做法：每次操作 1 从 X 出发 BFS 到距离 <= D，逐点乘 W mod L；操作 2 直接输出。
// 复杂度 O(sum |ball(X_k,D_k)| + Q)，最坏 O(QN)。只保证能过子任务 1（N,Q<=1000）与样例。
// 语义要点：多次浇水是可交换的乘法，所以点 v 的答案 = 覆盖它的所有操作 1 的 W 之积 mod L。
#include <cstdio>
#include <cstring>

namespace io {
static const int SZ = 1 << 20;
static char buf[SZ];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(long long &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = v;
    return true;
}
static const int OSZ = 1 << 20;
static char obuf[OSZ];
static int opos = 0;
inline void flush() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
inline void writeInt(long long x) {
    if (opos > OSZ - 32) flush();
    char t[24];
    int n = 0;
    if (x == 0) t[n++] = '0';
    while (x > 0) { t[n++] = (char)('0' + x % 10); x /= 10; }
    while (n) obuf[opos++] = t[--n];
    obuf[opos++] = '\n';
}
}  // namespace io

static const int MAXN = 200005;
static const int MAXE = 2 * MAXN;
static int N;
static long long L;
static int head[MAXN], nxt[MAXE], to[MAXE], ecnt = 0;
static int h[MAXN];
static int que[MAXN], dista[MAXN], stamp[MAXN];

static inline void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

int main() {
    long long n_, l_;
    if (!io::readInt(n_) || !io::readInt(l_)) return 0;
    N = (int)n_;
    L = l_;
    for (int i = 1; i <= N; i++) head[i] = -1;
    for (int i = 0; i < N - 1; i++) {
        long long a, b;
        io::readInt(a);
        io::readInt(b);
        addEdge((int)a, (int)b);
        addEdge((int)b, (int)a);
    }
    for (int i = 1; i <= N; i++) {
        long long x;
        io::readInt(x);
        h[i] = (int)x;
    }
    long long q_;
    io::readInt(q_);
    int cur = 0;
    for (long long k = 0; k < q_; k++) {
        long long t, x;
        io::readInt(t);
        io::readInt(x);
        int X = (int)x;
        if (t == 1) {
            long long d, w;
            io::readInt(d);
            io::readInt(w);
            int D = (int)d;
            long long W = w;
            cur++;
            int qh = 0, qt = 0;
            que[qt++] = X;
            stamp[X] = cur;
            dista[X] = 0;
            while (qh < qt) {
                int v = que[qh++];
                h[v] = (int)((long long)h[v] * W % L);
                if (dista[v] == D) continue;
                for (int e = head[v]; e != -1; e = nxt[e]) {
                    int u = to[e];
                    if (stamp[u] == cur) continue;
                    stamp[u] = cur;
                    dista[u] = dista[v] + 1;
                    que[qt++] = u;
                }
            }
        } else {
            io::writeInt(h[X]);
        }
    }
    io::flush();
    return 0;
}
