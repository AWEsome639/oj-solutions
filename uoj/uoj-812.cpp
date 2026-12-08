// UOJ #812 【UNR #7】火星式选拔
// 标准 IO + main
#include <cstdio>      /* getchar_unlocked, fwrite, stdout */

/* ============================================================================
 * 结论（推导见 uoj-812.md）：
 *   最终队伍 = ([l,r] 中防御力 b 最大的 k-1 人) ∪ {一名「末位选手」}
 *   记 t = [l,r] 中第 (k-1) 大的 b（k>=2），则「前 k-1 大」= {i in [l,r] : b_i >= t}
 *   P = max(l+k-1, [l,r] 中最靠右的满足 b_i >= t 的位置)
 *   q = [l,P] 中第 k 大的 b 的持有者（= P 时刻末位槽里的人）
 *   末位槽此后按 k=1 规则前进：先取 j = 第一个 >P 且 <=r 的满足 a_j >= b_q 的位置，
 *   再沿 nxt[x] = 第一个 >x 且 a >= b_x 的位置倍增跳跃；停在 <=r 的最后一个。
 * ==========================================================================*/

static const int MAXN = 500005;
static const int LOGN = 19;

/* ---------- 持久化线段树（值域 1..n，b 互不相同） ---------- */
struct PNode { int lc, rc, csz; long long csum; };
static PNode pst[MAXN * 21];   /* 合并成单结构：每次访问只碰一条 cache line */

static char obuf[1 << 25];   /* 输出缓冲（BSS，未触摸部分不进 RSS） */

static int n, q;
static int A[MAXN], B[MAXN];
static long long C[MAXN];
static int rootv[MAXN];
static int posOfB[MAXN];

/* ---------- 位置线段树（迭代，2 的幂） ---------- */
static int N;
/* 注意：N 为 >=n 的 2 的幂，n=5e5 时 2N=1048576 > 2*MAXN，故按 4*MAXN 开 */
static int tA[MAXN * 4], tB[MAXN * 4];

/* ---------- 倍增 ---------- */
static int nxtp[MAXN + 1];
static int up[LOGN + 1][MAXN + 1];

static inline int rdInt() {
    int c = getchar_unlocked();
    while (c < '0' || c > '9') {
        if (c == -1) return 0;
        c = getchar_unlocked();
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return v;
}

static int totn = 0;

static int update(int prev, int l, int r, int pos, long long cv) {
    int t = ++totn;
    pst[t] = pst[prev];
    pst[t].csz++;
    pst[t].csum += cv;
    if (l == r) return t;
    int mid = (l + r) >> 1;
    if (pos <= mid) pst[t].lc = update(pst[prev].lc, l, mid, pos, cv);
    else pst[t].rc = update(pst[prev].rc, mid + 1, r, pos, cv);
    return t;
}

/* 位置区间（由两版本差表示）中第 k 大的 b 值 */
static int queryKth(int u, int v, int l, int r, int k) {
    while (l < r) {
        int mid = (l + r) >> 1;
        int ru = pst[u].rc, rv = pst[v].rc;
        int rcCnt = pst[ru].csz - pst[rv].csz;
        if (k <= rcCnt) { u = ru; v = rv; l = mid + 1; }
        else { k -= rcCnt; u = pst[u].lc; v = pst[v].lc; r = mid; }
    }
    return l;
}

/* 位置区间中 b 值 >= qv 的 c 之和 */
static long long querySumGE(int u, int v, int l, int r, int qv) {
    if (r < qv) return 0;
    if (qv <= l) return pst[u].csum - pst[v].csum;
    int mid = (l + r) >> 1;
    if (qv > mid) return querySumGE(pst[u].rc, pst[v].rc, mid + 1, r, qv);
    return (pst[pst[u].rc].csum - pst[pst[v].rc].csum)
         + querySumGE(pst[u].lc, pst[v].lc, l, mid, qv);
}

/* [ql,qr] 中最靠右的满足 b_i >= v 的位置（0-indexed），无则 -1 */
static int findRightB(int node, int nl, int nr, int ql, int qr, int v) {
    if (nr < ql || qr < nl || tB[node] < v) return -1;
    if (nl == nr) return nl;
    int mid = (nl + nr) >> 1;
    int res = findRightB(node * 2 + 1, mid + 1, nr, ql, qr, v);
    if (res != -1) return res;
    return findRightB(node * 2, nl, mid, ql, qr, v);
}

/* [ql,qr] 中最靠左的满足 a_i >= v 的位置（0-indexed），无则 -1 */
static int findLeftA(int node, int nl, int nr, int ql, int qr, int v) {
    if (nr < ql || qr < nl || tA[node] < v) return -1;
    if (nl == nr) return nl;
    int mid = (nl + nr) >> 1;
    int res = findLeftA(node * 2, nl, mid, ql, qr, v);
    if (res != -1) return res;
    return findLeftA(node * 2 + 1, mid + 1, nr, ql, qr, v);
}

int main() {
    n = rdInt();
    q = rdInt();
    for (int i = 1; i <= n; i++) A[i] = rdInt();
    for (int i = 1; i <= n; i++) B[i] = rdInt();
    for (int i = 1; i <= n; i++) C[i] = (long long)rdInt();

    for (int i = 1; i <= n; i++) posOfB[B[i]] = i - 1; /* 0-indexed 位置 */

    for (int i = 1; i <= n; i++) rootv[i] = update(rootv[i - 1], 1, n, B[i], C[i]);

    N = 1;
    while (N < n) N <<= 1;
    for (int i = 0; i < 2 * N; i++) { tA[i] = 0; tB[i] = 0; }
    for (int i = 0; i < n; i++) { tA[N + i] = A[i + 1]; tB[N + i] = B[i + 1]; }
    for (int i = N - 1; i >= 1; i--) {
        tA[i] = tA[i * 2] > tA[i * 2 + 1] ? tA[i * 2] : tA[i * 2 + 1];
        tB[i] = tB[i * 2] > tB[i * 2 + 1] ? tB[i * 2] : tB[i * 2 + 1];
    }

    /* nxt[i] = 第一个 j>i 且 a_j >= b_i 的位置（0-indexed），n 表示不存在 */
    for (int i = 0; i < n; i++) {
        int r = findLeftA(1, 0, N - 1, i + 1, n - 1, B[i + 1]);
        nxtp[i] = (r == -1) ? n : r;
    }
    nxtp[n] = n;
    for (int i = 0; i <= n; i++) up[0][i] = nxtp[i];
    for (int kk = 1; kk <= LOGN; kk++)
        for (int i = 0; i <= n; i++) up[kk][i] = up[kk - 1][up[kk - 1][i]];

    int opos = 0;

    for (int qi = 0; qi < q; qi++) {
        int l = rdInt() - 1, r = rdInt() - 1, k = rdInt();
        long long ans = 0;
        int P;
        if (k > 1) {
            int t = queryKth(rootv[r + 1], rootv[l], 1, n, k - 1);
            ans = querySumGE(rootv[r + 1], rootv[l], 1, n, t);
            P = l + k - 1;
            int rm = findRightB(1, 0, N - 1, l, r, t);
            if (rm > P) P = rm;
        } else {
            P = l;
        }
        int qb = queryKth(rootv[P + 1], rootv[l], 1, n, k);
        int cur = posOfB[qb];
        int j = findLeftA(1, 0, N - 1, P + 1, r, qb);
        if (j != -1) {
            cur = j;
            for (int kk = LOGN; kk >= 0; kk--) {
                int nx = up[kk][cur];
                if (nx <= r) cur = nx;
            }
        }
        ans += C[cur + 1];

        if (ans == 0) { obuf[opos++] = '0'; }
        else {
            char tmp[24];
            int tl = 0;
            while (ans > 0) { tmp[tl++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
            while (tl > 0) obuf[opos++] = tmp[--tl];
        }
        obuf[opos++] = '\n';
    }
    fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
