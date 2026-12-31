#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static char val[MAXN];
static int sz[MAXN], lc[MAXN], rc[MAXN];
static unsigned pri[MAXN];
static int ptr = 0;

static inline int nodeSize(int x) { return x ? sz[x] : 0; }
static inline void upd(int x) { sz[x] = 1 + nodeSize(lc[x]) + nodeSize(rc[x]); }

static int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] > pri[b]) { rc[a] = merge(rc[a], b); upd(a); return a; }
    else { lc[b] = merge(a, lc[b]); upd(b); return b; }
}

// first k chars to left
static void split(int t, int k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    int ls = nodeSize(lc[t]);
    if (ls >= k) { b = t; split(lc[t], k, a, lc[t]); upd(b); }
    else { a = t; split(rc[t], k - ls - 1, rc[t], b); upd(a); }
}

static int newNode(char c) {
    int x = ++ptr;
    val[x] = c; sz[x] = 1; lc[x] = rc[x] = 0;
    pri[x] = (unsigned)((rand() & 0xffff) << 16) ^ (unsigned)(rand() & 0xffff);
    return x;
}

static char kth(int t, int k) {
    while (true) {
        int ls = nodeSize(lc[t]);
        if (k == ls) return val[t];
        if (k < ls) t = lc[t];
        else { k -= ls + 1; t = rc[t]; }
    }
}

int main() {
    srand(12345u);
    static char s[MAXN];
    if (scanf("%s", s) != 1) return 0;
    int n = (int)strlen(s), q;
    if (scanf("%d", &q) != 1) return 0;

    int root = 0;
    for (int i = 0; i < n; i++) root = merge(root, newNode(s[i]));

    string out;
    for (int qi = 0; qi < q; qi++) {
        int type;
        if (scanf("%d", &type) != 1) break;
        if (type == 3) {
            int y;
            scanf("%d", &y);
            out.push_back(kth(root, y));
            out.push_back('\n');
        } else {
            int x, y;
            scanf("%d %d", &x, &y);
            int a, b, mid, c;
            split(root, x, a, b);
            split(b, y - x + 1, mid, c);
            if (type == 1) root = merge(mid, merge(a, c));
            else root = merge(merge(a, c), mid);
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
