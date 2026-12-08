// LOJ 558 「Antileaf's Round」我们的 CPU 遭到攻击
// 动态森林 + 边权 + 黑白染色 + 查询 "到同连通块所有黑点的距离和"。
// LCT（带 makeroot/rev）维护虚子树信息：
//   边用独立 "边点" 表示，val[边点]=w，val[实点]=0，于是两点间距离 = 路径上 val 之和。
//   每个 splay 子树维护：C=黑点数，W=路径上 val 之和，A=各黑点到最左端距离和，B=到最右端距离和；
//   虚子树维护 c0=黑点数、s0=各黑点到该点的距离和。
//   查询 Q u：makeroot(u) 后 A[u] 即答案（此时 u 是最左端且含整块的信息）。
#include <cstdio>
#include <cstring>
#include <unordered_map>
using namespace std;

static const int MAXN = 500005;
static int ch[MAXN][2], fa[MAXN];
static int val[MAXN];
static char blk[MAXN], rev[MAXN];
static long long Cf[MAXN], Wf[MAXN], Af[MAXN], Bf[MAXN];
static long long c0[MAXN], s0[MAXN];
static int stk[MAXN];

static inline bool isroot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}
static inline void applyRev(int x) {
    if (!x) return;
    int t = ch[x][0]; ch[x][0] = ch[x][1]; ch[x][1] = t;
    long long q = Af[x]; Af[x] = Bf[x]; Bf[x] = q;
    rev[x] ^= 1;
}
static inline void pushdown(int x) {
    if (rev[x]) { applyRev(ch[x][0]); applyRev(ch[x][1]); rev[x] = 0; }
}
static inline void pushup(int x) {
    int L = ch[x][0], R = ch[x][1];
    long long cx = c0[x] + (blk[x] ? 1 : 0);
    long long C1, W1, A1, B1;
    if (L) {
        C1 = Cf[L] + cx;
        W1 = Wf[L] + val[x];
        A1 = Af[L] + s0[x] + cx * Wf[L];
        B1 = s0[x] + Bf[L] + Cf[L] * (long long)val[x];
    } else {
        C1 = cx; W1 = val[x]; A1 = s0[x]; B1 = s0[x];
    }
    if (R) {
        Cf[x] = C1 + Cf[R];
        Wf[x] = W1 + Wf[R];
        Af[x] = A1 + Af[R] + Cf[R] * W1;
        Bf[x] = Bf[R] + B1 + C1 * Wf[R];
    } else {
        Cf[x] = C1; Wf[x] = W1; Af[x] = A1; Bf[x] = B1;
    }
}
static inline void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    int w = ch[x][k ^ 1];
    if (!isroot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y; fa[y] = x;
    ch[y][k] = w; if (w) fa[w] = y;
    pushup(y); pushup(x);
}
static inline void splay(int x) {
    int top = 0, y = x;
    stk[top++] = y;
    while (!isroot(y)) { y = fa[y]; stk[top++] = y; }
    while (top) pushdown(stk[--top]);
    while (!isroot(x)) {
        int Y = fa[x], Z = fa[Y];
        if (!isroot(Y)) rotate(((ch[Y][0] == x) ^ (ch[Z][0] == Y)) ? x : Y);
        rotate(x);
    }
}
static inline void access(int x) {
    int y = 0;
    for (int z = x; z; z = fa[y = z]) {
        splay(z);
        int o = ch[z][1];
        if (o) { c0[z] += Cf[o]; s0[z] += Af[o] + (long long)val[z] * Cf[o]; }
        if (y) { c0[z] -= Cf[y]; s0[z] -= Af[y] + (long long)val[z] * Cf[y]; }
        ch[z][1] = y;
        if (y) fa[y] = z;
        pushup(z);
    }
    splay(x);
}
static inline void mkroot(int x) { access(x); applyRev(x); }

static inline void newNode(int x, int w) {
    ch[x][0] = ch[x][1] = fa[x] = 0;
    val[x] = w; blk[x] = 0; rev[x] = 0;
    c0[x] = s0[x] = 0;
    Cf[x] = 0; Wf[x] = w; Af[x] = 0; Bf[x] = 0;
}
static void linkUV(int u, int v, int w, int e) {
    newNode(e, w);
    mkroot(u);
    mkroot(v);
    fa[u] = e;
    c0[e] += Cf[u];
    s0[e] += Af[u] + (long long)val[e] * Cf[u];
    pushup(e);
    fa[e] = v;
    c0[v] += Cf[e];
    s0[v] += Af[e] + (long long)val[v] * Cf[e];
    pushup(v);
}
static void cutEdge(int u, int v, int e) {
    mkroot(u);
    access(v);
    splay(e);
    int L = ch[e][0], R = ch[e][1];
    ch[e][0] = ch[e][1] = 0;
    if (L) fa[L] = 0;
    if (R) fa[R] = 0;
    pushup(e);
}

// ---------- fast input ----------
static const int BUFSZ = 1 << 20;
static char inbuf[BUFSZ];
static int inpos = 0, inlen = 0;
static inline int rdChar() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    char c = inbuf[inpos++];
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
            inpos = 0;
            if (inlen <= 0) return -1;
        }
        c = inbuf[inpos++];
    }
    return (unsigned char)c;
}
static inline int rdInt() {
    int c = rdChar();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = rdChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
            inpos = 0;
            if (inlen <= 0) return (int)(sgn * x);
        }
        c = inbuf[inpos++];
    }
    inpos--;  // push back
    return (int)(sgn * x);
}

int main() {
    int n = rdInt(), m = rdInt(), k = rdInt();
    for (int i = 1; i <= n; i++) newNode(i, 0);
    static unordered_map<long long, int> emap;
    emap.reserve(1 << 19);
    emap.max_load_factor(0.7f);
    int tot = n;
    auto key = [](int a, int b) -> long long {
        if (a > b) { int t = a; a = b; b = t; }
        return (long long)a * 100001LL + b;
    };
    for (int i = 0; i < m; i++) {
        int u = rdInt(), v = rdInt(), w = rdInt();
        int e = ++tot;
        linkUV(u, v, w, e);
        emap[key(u, v)] = e;
    }
    for (int i = 0; i < k; i++) {
        int c = rdChar();
        while (c != 'L' && c != 'C' && c != 'F' && c != 'Q' && c != -1) c = rdChar();
        if (c == 'L') {
            int u = rdInt(), v = rdInt(), w = rdInt();
            int e = ++tot;
            linkUV(u, v, w, e);
            emap[key(u, v)] = e;
        } else if (c == 'C') {
            int u = rdInt(), v = rdInt();
            int e = emap[key(u, v)];
            cutEdge(u, v, e);
            emap.erase(key(u, v));
        } else if (c == 'F') {
            int u = rdInt();
            access(u);
            blk[u] ^= 1;
            pushup(u);
        } else if (c == 'Q') {
            int u = rdInt();
            mkroot(u);
            printf("%lld\n", Af[u]);
        }
    }
    return 0;
}
