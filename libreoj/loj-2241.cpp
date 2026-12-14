#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
struct SNode {
    int ch[2];
    int fa;
    int sz;
    unsigned char rev;
    int val;
};
static SNode tr[MAXN + 5];
static int posNode[MAXN + 5];
static int rankAtPos[MAXN + 5];
static int rootNode, n;

static inline int getsz(int x) { return x ? tr[x].sz : 0; }
static inline void pull(int x) { tr[x].sz = 1 + getsz(tr[x].ch[0]) + getsz(tr[x].ch[1]); }
static inline void applyRev(int x) {
    if (!x) return;
    int t = tr[x].ch[0]; tr[x].ch[0] = tr[x].ch[1]; tr[x].ch[1] = t;
    tr[x].rev ^= 1;
}
static inline void push(int x) {
    if (tr[x].rev) {
        applyRev(tr[x].ch[0]);
        applyRev(tr[x].ch[1]);
        tr[x].rev = 0;
    }
}
static int build(int l, int r, int fa) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    int x;
    if (mid == 1) x = 1;
    else if (mid == n + 2) x = n + 2;
    else x = rankAtPos[mid - 1] + 1;
    tr[x].fa = fa;
    tr[x].val = 0;
    tr[x].rev = 0;
    tr[x].ch[0] = build(l, mid - 1, x);
    tr[x].ch[1] = build(mid + 1, r, x);
    pull(x);
    return x;
}
static void rotateNode(int x) {
    int y = tr[x].fa, z = tr[y].fa;
    int k = (tr[y].ch[1] == x);
    int b = tr[x].ch[k ^ 1];
    if (z) tr[z].ch[tr[z].ch[1] == y] = x;
    tr[x].fa = z;
    tr[x].ch[k ^ 1] = y;
    tr[y].fa = x;
    tr[y].ch[k] = b;
    if (b) tr[b].fa = y;
    pull(y);
    pull(x);
}
static int stkPath[MAXN + 5];
static void splay(int x, int goal) {
    int top = 0, y = x;
    stkPath[top++] = y;
    while (tr[y].fa != goal) { y = tr[y].fa; stkPath[top++] = y; }
    while (top) push(stkPath[--top]);
    while (tr[x].fa != goal) {
        int p = tr[x].fa, g = tr[p].fa;
        if (g != goal) {
            if ((tr[p].ch[0] == x) == (tr[g].ch[0] == p)) rotateNode(p);
            else rotateNode(x);
        }
        rotateNode(x);
    }
    if (goal == 0) rootNode = x;
}
static int kth(int k) {
    int cur = rootNode;
    while (true) {
        push(cur);
        int ls = getsz(tr[cur].ch[0]);
        if (k <= ls) cur = tr[cur].ch[0];
        else if (k == ls + 1) return cur;
        else { k -= ls + 1; cur = tr[cur].ch[1]; }
    }
}
static void reverseRange(int l, int r) {
    if (l >= r) return;
    int x = kth(l);
    splay(x, 0);
    int y = kth(r + 2);
    splay(y, x);
    applyRev(tr[y].ch[0]);
}
static int getRankOfNode(int x) {
    int top = 0, y = x;
    stkPath[top++] = y;
    while (tr[y].fa) { y = tr[y].fa; stkPath[top++] = y; }
    while (top) push(stkPath[--top]);
    int rank = getsz(tr[x].ch[0]) + 1;
    while (tr[x].fa) {
        int p = tr[x].fa;
        if (tr[p].ch[1] == x) rank += getsz(tr[p].ch[0]) + 1;
        x = p;
    }
    return rank;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    vector<pair<int,int>> v(n);
    for (int i = 0; i < n; ++i) {
        int h;
        if (scanf("%d", &h) != 1) return 0;
        v[i] = make_pair(h, i);
    }
    sort(v.begin(), v.end());
    for (int r = 1; r <= n; ++r) {
        posNode[r] = r + 1;
        rankAtPos[v[r - 1].second + 1] = r;
    }
    rootNode = build(1, n + 2, 0);
    string out;
    out.reserve((size_t)n * 7);
    char buf[16];
    for (int i = 1; i <= n; ++i) {
        int node = posNode[i];
        int rank = getRankOfNode(node);
        int pos = rank - 1;
        int len = snprintf(buf, sizeof(buf), "%d%c", pos, i == n ? '\n' : ' ');
        out.append(buf, len);
        reverseRange(i, pos);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
