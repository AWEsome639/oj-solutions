#include <bits/stdc++.h>
using namespace std;

// bzoj P3689 "XOR" : first k smallest pairwise xor values.
// Persistent binary trie over each suffix + min-heap k-way merge.

static const int MAXN = 100005;
static const int MAXND = MAXN * 32 + 16;

static int ch[MAXND][2];
static int cnt[MAXND];
static int nodes = 0;

static int roots[MAXN];      // roots[i] = trie of a[i..n]
static unsigned int a[MAXN];

// insert value x into trie prev, return new root
static int insertVal(int prev, unsigned int x) {
    int root = ++nodes;
    ch[root][0] = ch[prev][0];
    ch[root][1] = ch[prev][1];
    cnt[root] = cnt[prev] + 1;
    int cur = root;
    for (int b = 30; b >= 0; --b) {
        int bit = (int)((x >> b) & 1u);
        int p = ch[prev][bit];
        int nn = ++nodes;
        ch[cur][bit] = nn;
        ch[nn][0] = ch[p][0];
        ch[nn][1] = ch[p][1];
        cnt[nn] = cnt[p] + 1;
        cur = nn;
        prev = p;
    }
    return root;
}

// t-th smallest value of (x xor y) over y in trie rooted at u  (1-indexed)
static unsigned int kthXor(int u, unsigned int x, int t) {
    unsigned int res = 0u;
    for (int b = 30; b >= 0; --b) {
        int bit = (int)((x >> b) & 1u);
        int same = ch[u][bit];
        if (cnt[same] >= t) {
            u = same;
        } else {
            t -= cnt[same];
            u = ch[u][bit ^ 1];
            res |= (1u << b);
        }
    }
    return res;
}

// ---------- fast IO ----------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readUInt(unsigned int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) {
        if (c == '-') return false; // not expected in this problem
        c = gc();
    }
    if (c == -1) return false;
    unsigned int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10u + (unsigned int)(c - '0');
        c = gc();
    }
    out = v;
    return true;
}

static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() {
    if (opos > 0) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
}

static inline void putChar(char c) {
    if (opos >= (int)sizeof(obuf)) flushOut();
    obuf[opos++] = c;
}

static void putUInt(unsigned int v) {
    char tmp[12];
    int t = 0;
    do { tmp[t++] = (char)('0' + (v % 10u)); v /= 10u; } while (v);
    while (t > 0) {
        if (opos >= (int)sizeof(obuf)) flushOut();
        obuf[opos++] = tmp[--t];
    }
}

struct HeapNode {
    unsigned int val;
    int idx;      // 1-based left position
    bool operator<(const HeapNode &o) const {
        if (val != o.val) return val > o.val;   // min-heap on val
        return idx > o.idx;
    }
};

static int ptrRank[MAXN];  // current rank for each left index

int main() {
    unsigned int un = 0, uk = 0;
    if (!readUInt(un) || !readUInt(uk)) {
        // empty / malformed input: nothing to do
        return 0;
    }
    int n = (int)un;
    unsigned int k = uk;
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) {
        unsigned int v = 0;
        if (!readUInt(v)) v = 0;
        a[i] = v;
    }

    // build suffix tries
    roots[n + 1] = 0;
    for (int i = n; i >= 1; --i) {
        roots[i] = insertVal(roots[i + 1], a[i]);
    }

    long long totalPairs = (long long)n * (long long)(n - 1) / 2;
    if (totalPairs <= 0) {
        // no pairs at all
        putChar('\n');
        flushOut();
        return 0;
    }
    if ((long long)k > totalPairs) k = (unsigned int)totalPairs;

    priority_queue<HeapNode> pq;
    for (int i = 1; i + 1 <= n; ++i) {
        ptrRank[i] = 1;
        HeapNode h;
        h.val = kthXor(roots[i + 1], a[i], 1);
        h.idx = i;
        pq.push(h);
    }

    bool first = true;
    for (unsigned int e = 0; e < k; ++e) {
        if (pq.empty()) break;
        HeapNode h = pq.top();
        pq.pop();
        if (!first) putChar(' ');
        first = false;
        putUInt(h.val);
        int i = h.idx;
        int mx = n - i;              // number of partners j > i
        if (ptrRank[i] < mx) {
            ++ptrRank[i];
            HeapNode nh;
            nh.val = kthXor(roots[i + 1], a[i], ptrRank[i]);
            nh.idx = i;
            pq.push(nh);
        }
    }
    putChar('\n');
    flushOut();
    return 0;
}
