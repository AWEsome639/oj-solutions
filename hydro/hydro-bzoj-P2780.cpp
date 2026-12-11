#include <bits/stdc++.h>
using namespace std;

static const int MAXS = 360005;
static const int MAXT = 100005;
static const int MAXN = 10005;

static int ch[MAXS][26];
static int failv[MAXS];
static int que[MAXS];
static int fhead[MAXS], fnxt[MAXS];
static int tin[MAXS], toutv[MAXS];
static int termv[60005], ansv[60005];
static int qhead[MAXS], qnext[60005];
static int lastp[MAXN];
static char texts[MAXT];
static int tstart[MAXN], tlen[MAXN];
static int bitv[MAXS];
static int phead[MAXS], pnext[MAXT], pcolor[MAXT];
static int stk[MAXS], sit[MAXS];

static void bitadd(int i, int v) {
    for (; i < MAXS; i += i & -i) bitv[i] += v;
}

static int bitsum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bitv[i];
    return s;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    static char buf[MAXS];
    int totlen = 0;
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        int L = (int)strlen(buf);
        tstart[i] = totlen;
        tlen[i] = L;
        memcpy(texts + totlen, buf, L);
        totlen += L;
    }
    int nodes = 0;
    for (int i = 0; i < q; i++) {
        scanf("%s", buf);
        int u = 0;
        for (int j = 0; buf[j]; j++) {
            int c = buf[j] - 'a';
            if (c < 0 || c > 25) continue;
            if (!ch[u][c]) ch[u][c] = ++nodes;
            u = ch[u][c];
        }
        termv[i] = u;
    }
    int qh = 0, qt = 0;
    for (int c = 0; c < 26; c++) {
        int v = ch[0][c];
        if (v) { failv[v] = 0; que[qt++] = v; }
    }
    while (qh < qt) {
        int u = que[qh++];
        for (int c = 0; c < 26; c++) {
            int v = ch[u][c];
            if (v) { failv[v] = ch[failv[u]][c]; que[qt++] = v; }
            else ch[u][c] = ch[failv[u]][c];
        }
    }
    for (int i = 0; i <= nodes + 1; i++) { fhead[i] = -1; phead[i] = -1; qhead[i] = -1; }
    for (int v = 1; v <= nodes; v++) {
        int p = failv[v];
        fnxt[v] = fhead[p];
        fhead[p] = v;
    }
    int timer = 1;
    tin[0] = 1;
    int sp = 0;
    stk[0] = 0;
    sit[0] = fhead[0];
    while (sp >= 0) {
        int u = stk[sp];
        int e = sit[sp];
        if (e == -1) { toutv[u] = timer; sp--; continue; }
        sit[sp] = fnxt[e];
        tin[e] = ++timer;
        stk[++sp] = e;
        sit[sp] = fhead[e];
    }
    int pc = 0;
    for (int i = 0; i < n; i++) {
        int u = 0;
        int e = tstart[i] + tlen[i];
        for (int j = tstart[i]; j < e; j++) {
            int c = texts[j] - 'a';
            if (c < 0 || c > 25) continue;
            u = ch[u][c];
            if (u) {
                pcolor[pc] = i + 1;
                pnext[pc] = phead[tin[u]];
                phead[tin[u]] = pc;
                pc++;
            }
        }
    }
    for (int i = 0; i < q; i++) {
        int r = toutv[termv[i]];
        qnext[i] = qhead[r];
        qhead[r] = i;
    }
    for (int p = 1; p <= timer; p++) {
        for (int e = phead[p]; e != -1; e = pnext[e]) {
            int col = pcolor[e];
            int lp = lastp[col];
            if (lp) bitadd(lp, -1);
            lastp[col] = p;
            bitadd(p, 1);
        }
        for (int qi = qhead[p]; qi != -1; qi = qnext[qi]) {
            int t = termv[qi];
            ansv[qi] = bitsum(toutv[t]) - bitsum(tin[t] - 1);
        }
    }
    for (int i = 0; i < q; i++) printf("%d\n", ansv[i]);
    return 0;
}
