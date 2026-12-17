#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;
static const int LOG = 20;

static int par_[MAXN];
static int depth_[MAXN];
static int head_[MAXN], nxt_[MAXN];
static int dfn_[MAXN], rnk_[MAXN], sz_[MAXN];
static int up_[LOG][MAXN];
static int ans_[MAXN];
static unsigned char isCar_[MAXN];
static int depCnt_[MAXN], depOff_[MAXN];
static int bucket_[MAXN];
static int vt_[2 * MAXN];
static int stk_[MAXN];
static int pidx_[2 * MAXN];
static int rep_[2 * MAXN];
static unsigned char liveCnt_[2 * MAXN];
static int lcaMark_[MAXN];
static int lcaList_[MAXN];

static const int BUFSIZE = 1 << 20;
static char inbuf_[BUFSIZE];
static int inLen_ = 0, inPos_ = 0;
static inline int readInt() {
    char c;
    while (true) {
        if (inPos_ >= inLen_) {
            inLen_ = (int)fread(inbuf_, 1, BUFSIZE, stdin);
            inPos_ = 0;
            if (inLen_ <= 0) return -1;
        }
        c = inbuf_[inPos_++];
        if (c >= '0' && c <= '9') break;
    }
    int x = c - '0';
    while (true) {
        if (inPos_ >= inLen_) {
            inLen_ = (int)fread(inbuf_, 1, BUFSIZE, stdin);
            inPos_ = 0;
            if (inLen_ <= 0) break;
        }
        c = inbuf_[inPos_];
        if (c < '0' || c > '9') break;
        inPos_++;
        x = x * 10 + (c - '0');
    }
    return x;
}

static char outbuf_[BUFSIZE];
static int outPos_ = 0;
static inline void flushOut() { fwrite(outbuf_, 1, outPos_, stdout); outPos_ = 0; }
static inline void putInt(int x) {
    if (outPos_ > BUFSIZE - 16) flushOut();
    if (x < 0) { outbuf_[outPos_++] = '-'; x = -x; }
    char tmp[12]; int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf_[outPos_++] = tmp[--t];
}

static int gLG = 1;
static inline int lca(int u, int v) {
    if (depth_[u] < depth_[v]) { int t = u; u = v; v = t; }
    int diff = depth_[u] - depth_[v];
    for (int j = 0; j < gLG; j++) {
        if ((diff >> j) & 1) u = up_[j][u];
    }
    if (u == v) return u;
    for (int j = gLG - 1; j >= 0; j--) {
        if (up_[j][u] != up_[j][v]) { u = up_[j][u]; v = up_[j][v]; }
    }
    return par_[u];
}

static int g_dfn[MAXN];
static bool cmpDfn(int x, int y) { return g_dfn[x] < g_dfn[y]; }

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    par_[0] = 0;
    head_[0] = -1;
    for (int i = 1; i < n; i++) {
        int p = readInt();
        par_[i] = p;
        nxt_[i] = head_[p];
        head_[p] = i;
        head_[i] = -1;
    }
    depth_[0] = 0;
    int maxDepth = 0;
    for (int i = 1; i < n; i++) {
        int dd = depth_[par_[i]] + 1;
        depth_[i] = dd;
        if (dd > maxDepth) maxDepth = dd;
    }
    gLG = 1;
    while ((1 << gLG) <= maxDepth) gLG++;
    if (gLG > LOG) gLG = LOG;
    for (int i = 0; i < n; i++) up_[0][i] = (i == 0 ? 0 : par_[i]);
    for (int j = 1; j < gLG; j++) {
        int *cur = up_[j], *prv = up_[j - 1];
        for (int i = 0; i < n; i++) cur[i] = prv[prv[i]];
    }
    for (int i = 0; i < n; i++) sz_[i] = 1;
    for (int i = n - 1; i >= 1; i--) sz_[par_[i]] += sz_[i];
    int top = 0;
    stk_[top++] = 0;
    int timer = 0;
    while (top > 0) {
        int u = stk_[--top];
        dfn_[u] = timer;
        rnk_[timer] = u;
        timer++;
        for (int e = head_[u]; e != -1; e = nxt_[e]) stk_[top++] = e;
    }
    for (int i = 0; i < n; i++) g_dfn[i] = dfn_[i];
    for (int i = 0; i < n; i++) { isCar_[i] = (unsigned char)readInt(); ans_[i] = -1; }
    for (int i = 0; i < n; i++) if (isCar_[i]) depCnt_[depth_[i]]++;
    int acc = 0;
    for (int d = 0; d <= n; d++) { depOff_[d] = acc; acc += depCnt_[d]; }
    {
        static int cur_[MAXN];
        for (int d = 0; d <= n; d++) cur_[d] = depOff_[d];
        for (int i = 0; i < n; i++) if (isCar_[i]) {
            int d = depth_[i];
            bucket_[cur_[d]++] = i;
        }
    }
    if (isCar_[0]) ans_[0] = 0;
    int stamp = 0;
    for (int d = 1; d <= n; d++) {
        int k = depCnt_[d];
        if (k == 0) continue;
        int *nodes = bucket_ + depOff_[d];
        sort(nodes, nodes + k, cmpDfn);
        if (k == 1) { ans_[nodes[0]] = d; continue; }
        stamp++;
        int nl = 0;
        for (int i = 0; i + 1 < k; i++) {
            int l = lca(nodes[i], nodes[i + 1]);
            if (lcaMark_[l] != stamp) { lcaMark_[l] = stamp; lcaList_[nl++] = l; }
        }
        sort(lcaList_, lcaList_ + nl, cmpDfn);
        int m = 0;
        int ia = 0, ib = 0;
        while (ia < k || ib < nl) {
            int v;
            if (ib >= nl || (ia < k && dfn_[nodes[ia]] < dfn_[lcaList_[ib]])) v = nodes[ia++];
            else if (ia >= k || dfn_[lcaList_[ib]] < dfn_[nodes[ia]]) v = lcaList_[ib++];
            else { v = nodes[ia]; ia++; ib++; }
            if (m == 0 || vt_[m - 1] != v) vt_[m++] = v;
        }
        if (vt_[0] != 0) {
            for (int t = m; t >= 1; t--) vt_[t] = vt_[t - 1];
            vt_[0] = 0;
            m++;
        }
        int sp = 0;
        stk_[sp++] = 0;
        pidx_[0] = -1;
        for (int i = 1; i < m; i++) {
            int v = vt_[i];
            while (sp > 0) {
                int a = vt_[stk_[sp - 1]];
                if (dfn_[a] <= dfn_[v] && dfn_[v] < dfn_[a] + sz_[a]) break;
                sp--;
            }
            pidx_[i] = stk_[sp - 1];
            stk_[sp++] = i;
        }
        for (int i = 0; i < m; i++) { liveCnt_[i] = 0; rep_[i] = 0; }
        for (int i = m - 1; i >= 1; i--) {
            int node = vt_[i];
            bool alive; int r;
            if (depth_[node] == d && isCar_[node]) { alive = true; r = node; }
            else { alive = (liveCnt_[i] == 1); r = rep_[i]; }
            int p = pidx_[i];
            if (!alive) continue;
            if (p == 0) {
                ans_[r] = d;
            } else {
                if (liveCnt_[p] == 0) { liveCnt_[p] = 1; rep_[p] = r; }
                else liveCnt_[p] = 2;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        putInt(ans_[i]);
        outbuf_[outPos_++] = (i == n - 1 ? '\n' : ' ');
    }
    flushOut();
    return 0;
}
