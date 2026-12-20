#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXE = MAXN * 2;

struct Func {
    unsigned long long a;
    unsigned long long b;
};

static inline Func compose(const Func &f, const Func &g) {
    // f is applied first, then g.
    Func res;
    res.a = f.a & g.a;
    res.b = (f.b & g.a) ^ g.b;
    return res;
}

struct Node {
    Func f; // forward order
    Func r; // reverse order
};

static Node seg[1 << 18];

static int eh[MAXN], et[MAXE], en[MAXE];
static int parentArr[MAXN], depthArr[MAXN], sz[MAXN], heavy[MAXN];
static int headArr[MAXN], posArr[MAXN];
static int optArr[MAXN];
static unsigned long long valArr[MAXN];

static int n, m, k;
static int edgeCnt;
static int baseSize;

static char inBuf[1 << 20];
static int inPos, inLen;

static inline int getChar() {
    if (inPos >= inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return (int)(unsigned char)inBuf[inPos++];
}

template <class T>
static inline bool readUInt(T &out) {
    int c;
    do {
        c = getChar();
        if (c == -1) return false;
    } while (c < '0' || c > '9');

    unsigned long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned long long)(c - '0');
        c = getChar();
    }
    out = (T)x;
    return true;
}

static char outBuf[1 << 22];
static int outLen;

static inline void writeULL(unsigned long long x) {
    char tmp[24];
    int len = 0;
    if (x == 0) {
        tmp[len++] = '0';
    } else {
        while (x > 0) {
            tmp[len++] = (char)('0' + (int)(x % 10));
            x /= 10;
        }
    }
    while (len > 0) outBuf[outLen++] = tmp[--len];
    outBuf[outLen++] = '\n';
}

static inline void addEdge(int u, int v) {
    et[edgeCnt] = v;
    en[edgeCnt] = eh[u];
    eh[u] = edgeCnt++;
}

static inline Func makeFunc(int op, unsigned long long x) {
    Func f;
    if (op == 1) {
        f.a = x;
        f.b = 0;
    } else if (op == 2) {
        f.a = ~x;
        f.b = x;
    } else {
        f.a = ~0ULL;
        f.b = x;
    }
    return f;
}

static inline Func queryForward(int l, int r) {
    Func left, right;
    left.a = right.a = ~0ULL;
    left.b = right.b = 0;

    l += baseSize;
    r += baseSize;

    while (l < r) {
        if (l & 1) {
            left = compose(left, seg[l].f);
            ++l;
        }
        if (r & 1) {
            --r;
            right = compose(seg[r].f, right);
        }
        l >>= 1;
        r >>= 1;
    }
    return compose(left, right);
}

static inline Func queryBackward(int l, int r) {
    Func left, right;
    left.a = right.a = ~0ULL;
    left.b = right.b = 0;

    l += baseSize;
    r += baseSize;

    while (l < r) {
        if (l & 1) {
            left = compose(seg[l].r, left);
            ++l;
        }
        if (r & 1) {
            --r;
            right = compose(right, seg[r].r);
        }
        l >>= 1;
        r >>= 1;
    }
    return compose(right, left);
}

static inline unsigned long long getAnswer(const Func &f, unsigned long long z) {
    if (k < 64) z &= ((1ULL << k) - 1ULL);

    unsigned long long ans = 0;
    bool tight = true;

    for (int i = k - 1; i >= 0; --i) {
        unsigned long long bit = 1ULL << i;
        int bi = (int)((f.b >> i) & 1ULL);
        int ai = (int)((f.a >> i) & 1ULL);

        int out0 = bi;
        int out1 = ai ^ bi;
        int zi = (int)((z >> i) & 1ULL);

        if (!tight) {
            if (out0 | out1) ans |= bit;
        } else {
            if (zi == 0) {
                if (out0) ans |= bit;
            } else {
                if (out0) {
                    ans |= bit;
                    tight = false;
                } else if (out1) {
                    ans |= bit;
                } else {
                    tight = false;
                }
            }
        }
    }
    return ans;
}

int main() {
    if (!readUInt(n)) return 0;
    readUInt(m);
    readUInt(k);

    for (int i = 1; i <= n; ++i) {
        int op;
        unsigned long long x;
        readUInt(op);
        readUInt(x);
        optArr[i] = op;
        valArr[i] = x;
    }

    for (int i = 1; i <= n; ++i) eh[i] = -1;

    for (int i = 1; i < n; ++i) {
        int u, v;
        readUInt(u);
        readUInt(v);
        addEdge(u, v);
        addEdge(v, u);
    }

    // Build parent/depth order without recursion.
    static int order[MAXN];
    int orderLen = 0;
    parentArr[1] = 0;
    depthArr[1] = 0;
    order[orderLen++] = 1;

    for (int i = 0; i < orderLen; ++i) {
        int u = order[i];
        for (int e = eh[u]; e != -1; e = en[e]) {
            int v = et[e];
            if (v == parentArr[u]) continue;
            parentArr[v] = u;
            depthArr[v] = depthArr[u] + 1;
            order[orderLen++] = v;
        }
    }

    // Subtree sizes and heavy sons.
    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = orderLen - 1; i >= 0; --i) {
        int u = order[i];
        int bestSize = 0;
        int bestSon = 0;
        for (int e = eh[u]; e != -1; e = en[e]) {
            int v = et[e];
            if (v == parentArr[u]) continue;
            sz[u] += sz[v];
            if (sz[v] > bestSize) {
                bestSize = sz[v];
                bestSon = v;
            }
        }
        heavy[u] = bestSon;
    }

    // Heavy-light decomposition.
    static int stk[MAXN];
    int top = 0;
    headArr[1] = 1;
    stk[top++] = 1;

    int curPos = 0;
    while (top > 0) {
        int u = stk[--top];
        int h = headArr[u];

        for (int v = u; v != 0; v = heavy[v]) {
            headArr[v] = h;
            posArr[v] = curPos++;

            for (int e = eh[v]; e != -1; e = en[e]) {
                int w = et[e];
                if (w != parentArr[v] && w != heavy[v]) {
                    headArr[w] = w;
                    stk[top++] = w;
                }
            }
        }
    }

    // Segment tree size.
    baseSize = 1;
    while (baseSize < n) baseSize <<= 1;

    for (int i = 0; i < (baseSize << 1); ++i) {
        seg[i].f.a = seg[i].r.a = ~0ULL;
        seg[i].f.b = seg[i].r.b = 0;
    }

    for (int u = 1; u <= n; ++u) {
        Func f = makeFunc(optArr[u], valArr[u]);
        int idx = baseSize + posArr[u];
        seg[idx].f = f;
        seg[idx].r = f;
    }

    for (int i = baseSize - 1; i >= 1; --i) {
        seg[i].f = compose(seg[i << 1].f, seg[i << 1 | 1].f);
        seg[i].r = compose(seg[i << 1 | 1].r, seg[i << 1].r);
    }

    for (int qi = 0; qi < m; ++qi) {
        int type, x, y;
        unsigned long long z;
        readUInt(type);
        readUInt(x);
        readUInt(y);
        readUInt(z);

        if (type == 2) {
            int idx = baseSize + posArr[x];
            Func f = makeFunc(y, z);
            seg[idx].f = f;
            seg[idx].r = f;

            idx >>= 1;
            while (idx > 0) {
                seg[idx].f = compose(seg[idx << 1].f, seg[idx << 1 | 1].f);
                seg[idx].r = compose(seg[idx << 1 | 1].r, seg[idx << 1].r);
                idx >>= 1;
            }
        } else {
            Func left, right;
            left.a = right.a = ~0ULL;
            left.b = right.b = 0;

            int u = x;
            int v = y;

            while (headArr[u] != headArr[v]) {
                if (depthArr[headArr[u]] > depthArr[headArr[v]]) {
                    Func part = queryBackward(posArr[headArr[u]], posArr[u] + 1);
                    left = compose(left, part);
                    u = parentArr[headArr[u]];
                } else {
                    Func part = queryForward(posArr[headArr[v]], posArr[v] + 1);
                    right = compose(part, right);
                    v = parentArr[headArr[v]];
                }
            }

            if (depthArr[u] >= depthArr[v]) {
                Func part = queryBackward(posArr[v], posArr[u] + 1);
                left = compose(left, part);
            } else {
                Func part = queryForward(posArr[u], posArr[v] + 1);
                right = compose(part, right);
            }

            Func total = compose(left, right);
            writeULL(getAnswer(total, z));
        }
    }

    fwrite(outBuf, 1, (size_t)outLen, stdout);
    return 0;
}
