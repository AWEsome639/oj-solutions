// UOJ #745 【ZJOI2022】深搜
// 期望最小值 -> 按权值扫描线 + 颜色(黑=权值>=V) 的 DFS「首次命中概率」= 1/(c_u+1)
// dp_x = [x 黑] + sum_{y in son_x} dp_y * f_{x,y},  f_{u,y} = [y 黑]/(c_u+1)  (c_u 按 y 是否纯黑子树分两档)
// 白->黑 只发生一次、非纯黑->纯黑 只发生一次 => 整体 DDP；重链各建一棵按轻子树大小折半的线段树 (等效全局平衡二叉树)
// O(n log n) / 1024MB。全部迭代化，无递归 dfs，避免链上 4e5 深度爆栈。
#include <bits/stdc++.h>
using namespace std;

static const int N = 400100;
static const int MOD = 998244353;

/* ---------- fast io ---------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline char rdc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
    }
    return ibuf[ipos++];
}
static inline int rd() {
    int x = 0, c = (unsigned char)rdc();
    while (c && (c < '0' || c > '9')) c = (unsigned char)rdc();
    if (!c) return -1;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = (unsigned char)rdc(); }
    return x;
}
static inline void ADD(int &x, int y) { if ((x += y) >= MOD) x -= MOD; }

/* ---------- globals ---------- */
int T, n, RT, a[N], b[N], m, INV[N], res;
int dfnx[N], revx[N], topx[N], botx[N], sonx[N], fax[N], depx[N], szx[N], tot;
bool col[N], asc[N];
int c[N];
vector<int> v[N], w[N];
int lid[N][2], lis[N];
int ordx[N];

/* ---------- DDP 四元组 ---------- */
struct dat {
    int kd, bd, ks, bs;
    dat() : kd(0), bd(0), ks(0), bs(0) {}
    dat(int KD, int BD, int KS, int BS) : kd(KD), bd(BD), ks(KS), bs(BS) {}
};
static inline dat operator*(const dat &u, const dat &v) {
    dat r;
    r.kd = (long long)u.kd * v.kd % MOD;
    r.bd = ((long long)u.kd * v.bd + u.bd) % MOD;
    r.ks = ((long long)u.ks * v.kd + v.ks) % MOD;
    r.bs = ((long long)u.ks * v.bd + u.bs + v.bs) % MOD;
    return r;
}

int cnt;
int rt[N];
struct SegTree { int ch[2], l, r; dat tr; } seg[N << 3];

void build(int &x, int l, int r) {
    x = ++cnt;
    seg[x].l = l; seg[x].r = r; seg[x].tr = dat();
    if (l == r) return;
    int L = l + 1, R = r;
    int B = (revx[r] == botx[topx[revx[r]]] ? 0 : szx[revx[r + 1]]);
    while (L < R) {
        int mid = (L + R + 1) >> 1;
        if (szx[revx[l]] - szx[revx[mid]] < szx[revx[mid]] - B) L = mid; else R = mid - 1;
    }
    build(seg[x].ch[0], l, R - 1);
    build(seg[x].ch[1], L, r);
}

void reset_seg(int x, int P, dat val) {
    if (seg[x].l == seg[x].r) { seg[x].tr = val; return; }
    if (P <= seg[seg[x].ch[0]].r) reset_seg(seg[x].ch[0], P, val);
    else reset_seg(seg[x].ch[1], P, val);
    seg[x].tr = seg[seg[x].ch[0]].tr * seg[seg[x].ch[1]].tr;
}

void account(int x, int tp) {
    if (topx[x] == RT) return;
    int p = fax[topx[x]];
    int dp = seg[rt[topx[x]]].tr.bd, dps = seg[rt[topx[x]]].tr.bs;
    if (tp == 1) { ADD(lid[p][asc[topx[x]]], dp); ADD(lis[p], dps); }
    else { ADD(lid[p][asc[topx[x]]], MOD - dp); ADD(lis[p], MOD - dps); }
}

void reset_node(int x) {
    int dp = (col[x] ? (int)(((long long)lid[x][0] * INV[c[x]] + (long long)lid[x][1] * INV[c[x] + 1] + 1) % MOD) : 0);
    int dps = lis[x] + dp; if (dps >= MOD) dps -= MOD;
    int k = col[x] ? INV[c[x] + asc[sonx[x]]] : 0;
    reset_seg(rt[topx[x]], dfnx[x], dat(k, dp, k, dps));
}

void flip(int x) {
    for (int i = x; i; i = fax[topx[i]]) account(i, -1);
    col[x] = true;
    for (int i = x; i; i = fax[topx[i]]) { reset_node(i); account(i, 1); }
    while (x != RT && !c[x] && col[x]) {
        int y = (sonx[fax[x]] == x ? fax[x] : x);
        for (int i = y; i; i = fax[topx[i]]) account(i, -1);
        asc[x] = true; c[fax[x]]--;
        for (int i = y; i; i = fax[topx[i]]) { reset_node(i); account(i, 1); }
        x = fax[x];
    }
}

/* ---------- 建树：BFS 定序 + 逆序求 size/son + 迭代求重链 ---------- */
void build_rooted() {
    int qh = 0, qt = 0;
    ordx[qt++] = RT; fax[RT] = 0; depx[RT] = 0;
    while (qh < qt) {
        int x = ordx[qh++];
        for (size_t i = 0; i < v[x].size(); i++) {
            int y = v[x][i];
            if (y == fax[x]) continue;
            fax[y] = x; depx[y] = depx[x] + 1; ordx[qt++] = y;
        }
    }
    for (int i = qt - 1; i >= 0; i--) {
        int x = ordx[i];
        szx[x] = 1; sonx[x] = 0;
        for (size_t j = 0; j < v[x].size(); j++) {
            int y = v[x][j];
            if (y == fax[x]) continue;
            szx[x] += szx[y];
            if (szx[y] > szx[sonx[x]]) sonx[x] = y;
        }
    }
}

void decompose() {
    tot = 0;
    static int st[N];
    int sp = 0;
    topx[RT] = RT;
    st[sp++] = RT;
    while (sp) {
        int x = st[--sp];
        dfnx[x] = ++tot; revx[tot] = x;
        botx[topx[x]] = x;
        for (size_t i = 0; i < v[x].size(); i++) {
            int y = v[x][i];
            if (y == fax[x] || y == sonx[x]) continue;
            topx[y] = y; st[sp++] = y;
        }
        if (sonx[x]) { topx[sonx[x]] = topx[x]; st[sp++] = sonx[x]; }
    }
}

void mina() {
    n = rd(); RT = rd();
    if (n < 1 || n > 400000 || RT < 1 || RT > n) abort();   // 硬约束：越界直接 abort，不产出脏数据
    cnt = 0; res = 0;
    INV[1] = 1;
    for (int i = 2; i <= n; i++) INV[i] = (int)((long long)INV[MOD % i] * (MOD - MOD / i) % MOD);
    for (int i = 1; i <= n; i++) { a[i] = rd(); b[i] = a[i]; }
    sort(b + 1, b + n + 1);
    m = (int)(unique(b + 1, b + n + 1) - b - 1);
    for (int i = 1; i <= n; i++) {
        int id = (int)(lower_bound(b + 1, b + m + 1, a[i]) - b);
        w[id].push_back(i);
    }
    for (int i = 1; i < n; i++) { int x = rd(), y = rd(); v[x].push_back(y); v[y].push_back(x); }
    build_rooted();
    decompose();
    for (int i = 1; i <= n; i++) if (topx[i] == i) build(rt[i], dfnx[i], dfnx[botx[i]]);
    for (int i = 1; i <= n; i++) { col[i] = false; asc[i] = false; c[i] = 0; lid[i][0] = lid[i][1] = 0; lis[i] = 0; }
    for (int i = 1; i <= n; i++) if (i != RT) c[fax[i]]++;
    for (int i = m; i >= 1; i--) {
        for (size_t j = 0; j < w[i].size(); j++) flip(w[i][j]);
        w[i].clear();
        res = (int)(((long long)seg[rt[RT]].tr.bs * (b[i] - b[i - 1]) + res) % MOD);
    }
    printf("%d\n", res);
    for (int i = 1; i <= n; i++) v[i].clear();
}

int main() {
    T = rd();
    while (T-- > 0) mina();
    return 0;
}
