#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int rd() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

/* LCT with virtual-subtree (子树的异或) aggregation.
   node value val[x]; vir[x] = xor of S[] of virtual children;
   S[x] = xor of (val^vir) over the splay subtree;  sum[x]=S[x] */
int n, m;
vector<int> ch0, ch1, fa, stk;
vector<long long> val, sm, vir;
vector<char> rvk;

static inline void pushup(int x) {
    sm[x] = sm[ch0[x]] ^ sm[ch1[x]] ^ val[x] ^ vir[x];
}
static inline void applyrev(int x) {
    if (!x) return;
    int t = ch0[x]; ch0[x] = ch1[x]; ch1[x] = t;
    rvk[x] ^= 1;
}
static inline void pushdown(int x) {
    if (rvk[x]) { applyrev(ch0[x]); applyrev(ch1[x]); rvk[x] = 0; }
}
static inline bool isroot(int x) {
    int f = fa[x];
    return f == 0 || (ch0[f] != x && ch1[f] != x);
}

static void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch1[y] == x);
    int w = k ? ch0[x] : ch1[x];
    if (!isroot(y)) { if (ch1[z] == y) ch1[z] = x; else ch0[z] = x; }
    fa[x] = z;
    if (k) { ch0[x] = y; ch1[y] = w; }
    else   { ch1[x] = y; ch0[y] = w; }
    fa[y] = x;
    if (w) fa[w] = y;
    pushup(y); pushup(x);
}

static void splay(int x) {
    int top = 0, y = x;
    stk[top++] = y;
    while (!isroot(y)) { y = fa[y]; stk[top++] = y; }
    while (top) pushdown(stk[--top]);
    while (!isroot(x)) {
        int p = fa[x], g = fa[p];
        if (!isroot(p)) {
            if ((ch0[p] == x) == (ch0[g] == p)) rotate(p);
            else rotate(x);
        }
        rotate(x);
    }
    pushup(x);
}

static void access(int x) {
    int orig = x, y = 0;
    while (x) {
        splay(x);
        if (ch1[x]) vir[x] ^= sm[ch1[x]];
        if (y) vir[x] ^= sm[y];
        ch1[x] = y;
        if (y) fa[y] = x;
        pushup(x);
        y = x;
        x = fa[x];
    }
    splay(orig);
}

static void makeroot(int x) { access(x); applyrev(x); }

static void link(int x, int y) {
    makeroot(x);
    access(y);
    vir[y] ^= sm[x];
    fa[x] = y;
    pushup(y);
}

static void cut(int x, int y) {
    makeroot(x);
    access(y);
    /* path is exactly x-y */
    ch0[y] = 0;
    fa[x] = 0;
    pushup(y);
}

int main() {
    rd(); /* id */
    n = rd(); m = rd();
    ch0.assign(n + 1, 0); ch1.assign(n + 1, 0); fa.assign(n + 1, 0);
    stk.assign(n + 5, 0);
    val.assign(n + 1, 0); sm.assign(n + 1, 0); vir.assign(n + 1, 0);
    rvk.assign(n + 1, 0);

    for (int i = 0; i < n - 1; i++) {
        int x = rd(), y = rd();
        link(x, y);
    }

    unsigned long long seed = (unsigned long long)chrono::steady_clock::now().time_since_epoch().count();
    seed ^= (unsigned long long)(size_t)&n * 0x9e3779b97f4a7c15ULL;
    {
        std::random_device rdev;
        seed ^= ((unsigned long long)rdev() << 32) ^ (unsigned long long)rdev();
    }
    std::mt19937_64 rng(seed);

    vector<int> pa, pb;
    vector<long long> pr;
    pa.reserve(m + 1); pb.reserve(m + 1); pr.reserve(m + 1);
    pa.push_back(0); pb.push_back(0); pr.push_back(0);

    long long total = 0;
    string out;
    out.reserve((size_t)m * 4);

    for (int i = 0; i < m; i++) {
        int t = rd();
        if (t == 1) {
            int x = rd(), y = rd(), u = rd(), v = rd();
            cut(x, y);
            link(u, v);
        } else if (t == 2) {
            int x = rd(), y = rd();
            long long r = (long long)rng();
            if (r == 0) r = 0x123456789abcdefLL;
            access(x); val[x] ^= r; pushup(x);
            access(y); val[y] ^= r; pushup(y);
            total ^= r;
            pa.push_back(x); pb.push_back(y); pr.push_back(r);
        } else if (t == 3) {
            int k = rd();
            long long r = pr[k];
            int x = pa[k], y = pb[k];
            access(x); val[x] ^= r; pushup(x);
            access(y); val[y] ^= r; pushup(y);
            total ^= r;
        } else {
            int x = rd(), y = rd();
            makeroot(x);
            access(y);
            long long g = val[y] ^ vir[y];
            out += (g == total) ? "YES\n" : "NO\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
