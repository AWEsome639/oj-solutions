#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 3005;
static const int MAXS = MAXN * 2;

static int n;
static char s[MAXN];
static int len_[MAXS], link_[MAXS], nxt_[MAXS][2], cnt_[MAXS];
static int sz, last_;
static int buc[MAXS], ord_[MAXS];

static int samNew(int l) {
    len_[sz] = l; link_[sz] = -1; nxt_[sz][0] = nxt_[sz][1] = -1; cnt_[sz] = 0;
    return sz++;
}

static void samExtend(int c) {
    int cur = samNew(len_[last_] + 1);
    cnt_[cur] = 1;
    int p = last_;
    while (p != -1 && nxt_[p][c] == -1) { nxt_[p][c] = cur; p = link_[p]; }
    if (p == -1) {
        link_[cur] = 0;
    } else {
        int q = nxt_[p][c];
        if (len_[p] + 1 == len_[q]) {
            link_[cur] = q;
        } else {
            int clone = samNew(len_[p] + 1);
            nxt_[clone][0] = nxt_[q][0];
            nxt_[clone][1] = nxt_[q][1];
            link_[clone] = link_[q];
            cnt_[clone] = 0;
            while (p != -1 && nxt_[p][c] == q) { nxt_[p][c] = clone; p = link_[p]; }
            link_[q] = clone;
            link_[cur] = clone;
        }
    }
    last_ = cur;
}

static char obuf[1 << 16];
static int opos = 0;
static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void putInt(int x) {
    char tmp[12]; int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) { if (opos == (int)sizeof(obuf)) flushOut(); obuf[opos++] = tmp[--t]; }
    if (opos == (int)sizeof(obuf)) flushOut();
    obuf[opos++] = '\n';
}

static void dfsOut(int u) {
    for (int c = 0; c < 2; ++c) {
        int v = nxt_[u][c];
        if (v == -1) continue;
        if (cnt_[v] > 1) putInt(cnt_[v]);
        dfsOut(v);
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    if (n > MAXN - 2) n = MAXN - 2;
    if (scanf("%s", s) != 1) return 0;
    sz = 0; last_ = samNew(0);
    for (int i = 0; i < n; ++i) samExtend(s[i] == '1' ? 1 : 0);
    for (int i = 0; i < sz; ++i) buc[i] = 0;
    for (int i = 0; i < sz; ++i) ++buc[len_[i]];
    for (int i = 1; i <= n; ++i) buc[i] += buc[i - 1];
    for (int i = sz - 1; i >= 0; --i) ord_[--buc[len_[i]]] = i;
    for (int i = sz - 1; i > 0; --i) {
        int v = ord_[i];
        if (link_[v] >= 0) cnt_[link_[v]] += cnt_[v];
    }
    dfsOut(0);
    flushOut();
    return 0;
}
