// UOJ #295 【ZJOI2017】线段树
// 广义线段树（m 不取中点，深度可达 O(n)），n,m <= 2e5。
// 求 sum_{v in S_[l,r]} dist(u,v)。
//
// 关键：S_[l,r]（区间 [l,r] 的极小覆盖点集）在广义线段树上大小可达 O(n)，
// 不能枚举。用「覆盖点 = 某部分节点的内部孩子」的结构：
//
//   P = root->leaf(l) 的路径，Q = root->leaf(r) 的路径，
//   记 ql = P 上最低的、区间被 [l,r] 包含的祖先（topmost inside），
//       qr = Q 上同理。
//   则 S = {ql, qr}
//          ∪ { rsib(y) : y 是 P 上某节点 w 的左孩子(即 l<=m_w)，w 是 ql 的真祖先，且 R(w)<r }
//          ∪ { lsib(y) : y 是 Q 上某节点 w 的右孩子(即 r>m_w)，  w 是 qr 的真祖先，且 L(w)>l }
//   （排除 R(w)=r / L(w)=l 的情形正好避开 ql/qr 的重复计数）
//
// 每个覆盖点 v 满足 v = child(w)，故 dist(u,v) = dist(u,w) + 1 - 2*[u in subtree(v)]；
// 至多一个 v 包含 u（覆盖点两两不交）。
// 而 w 都落在 root->leaf 的路径上，于是 dist(u,w) 的求和可用
// 「沿根路径的左/右孩子前缀个数与前缀深度和」+ 二分上跳 O(log n) 解决。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXV = 400005; // 2n-1 <= 399999
static const int LOG  = 19;     // 2^18 > 200000
static const int BUFSZ = 1 << 24;

static char inbuf[BUFSZ];
static int  inN = 0, inP = 0;

static inline int readInt() {
    while (inP < inN && (inbuf[inP] < '0' || inbuf[inP] > '9')) ++inP;
    int x = 0;
    while (inP < inN && inbuf[inP] >= '0' && inbuf[inP] <= '9') {
        x = x * 10 + (inbuf[inP] - '0');
        ++inP;
    }
    return x;
}

static int n, N;
static int Lv[MAXV], Rv[MAXV];
static int par[MAXV], lch[MAXV], rch[MAXV];
static int dep[MAXV];
static int up[LOG][MAXV];
static int cntL[MAXV], cntR[MAXV];      // 根路径上「是左/右孩子」的点数
static long long sumL[MAXV], sumR[MAXV]; // 上述点的深度和
static int leafOf[MAXV];
static int mvals[MAXV];

// 栈（建树用）
static int stLo[MAXV], stHi[MAXV], stPar[MAXV];

static int lca(int a, int b) {
    if (dep[a] < dep[b]) { int t = a; a = b; b = t; }
    int k = dep[a] - dep[b];
    for (int i = 0; i < LOG; ++i)
        if ((k >> i) & 1) a = up[i][a];
    if (a == b) return a;
    for (int i = LOG - 1; i >= 0; --i)
        if (up[i][a] != up[i][b]) { a = up[i][a]; b = up[i][b]; }
    return par[a];
}

// x 的深度为 d 的祖先（保证 d <= dep[x]）
static inline int ancAt(int x, int d) {
    int k = dep[x] - d;
    for (int i = 0; i < LOG; ++i)
        if ((k >> i) & 1) x = up[i][x];
    return x;
}

// 最高（离根最近）的满足「区间被 [l,r] 包含」的 x 的祖先
static inline int highestInside(int x, int l, int r) {
    for (int i = LOG - 1; i >= 0; --i) {
        int a = up[i][x];
        if (a != x && Lv[a] >= l && Rv[a] <= r) x = a;
    }
    return x;
}

// 最高的满足 R < r 的祖先
static inline int highestRLess(int x, int r) {
    for (int i = LOG - 1; i >= 0; --i) {
        int a = up[i][x];
        if (a != x && Rv[a] < r) x = a;
    }
    return x;
}

// 最高的满足 L > l 的祖先
static inline int highestLGreater(int x, int l) {
    for (int i = LOG - 1; i >= 0; --i) {
        int a = up[i][x];
        if (a != x && Lv[a] > l) x = a;
    }
    return x;
}

static long long dist2(int a, int b) {
    return (long long)dep[a] + dep[b] - 2LL * dep[lca(a, b)];
}

static long long query(int u, int l, int r) {
    if (l == r) return dist2(u, leafOf[l]);
    int LL = leafOf[l], RR = leafOf[r];
    int z = lca(LL, RR);
    if (Lv[z] == l && Rv[z] == r) return dist2(u, z); // 整棵覆盖点就是 z

    int ql = highestInside(LL, l, r);
    int qr = highestInside(RR, l, r);

    long long ans = dist2(u, ql) + dist2(u, qr);

    // ---- P 侧：w 为 ql 的真祖先，孩子 c(在 P 上) 是左孩子，R(w) < r ----
    {
        int gu = lca(u, LL), Du = dep[gu];
        int dhi = dep[ql] - 1;                       // w 的最高深度
        int dlo = dep[highestRLess(LL, r)];          // w 的最低深度(满足 R(w)<r)
        if (dhi >= dlo) {
            int xhi = ancAt(LL, dhi + 1);            // c 的最深
            int xlo = ancAt(LL, dlo);                // c 的最浅的上一层
            long long c1 = cntL[xhi] - cntL[xlo];
            long long s1 = sumL[xhi] - sumL[xlo];    // sum dep(c) = sum (dep(w)+1)
            long long cA = 0, sA = 0;
            int cap = min(dhi + 1, Du + 1);          // dep(w)<=Du  <=> dep(c)<=Du+1
            if (cap >= dlo + 1) {
                int xc = ancAt(LL, cap);
                cA = cntL[xc] - cntL[xlo];
                sA = sumL[xc] - sumL[xlo];
            }
            // sum dist(u,w) = c1*dep[u] + sum dep(w) - 2*(sum_{dep<=Du}dep(w) + 其余*Du)
            long long sumDepW = s1 - c1;
            long long sumLca = (sA - cA) + (c1 - cA) * (long long)Du;
            ans += c1 * (long long)dep[u] + sumDepW - 2LL * sumLca + c1;
        }
    }

    // ---- Q 侧：w 为 qr 的真祖先，孩子 c(在 Q 上) 是右孩子，L(w) > l ----
    {
        int gu = lca(u, RR), Du = dep[gu];
        int dhi = dep[qr] - 1;
        int dlo = dep[highestLGreater(RR, l)];
        if (dhi >= dlo) {
            int xhi = ancAt(RR, dhi + 1);
            int xlo = ancAt(RR, dlo);
            long long c2 = cntR[xhi] - cntR[xlo];
            long long s2 = sumR[xhi] - sumR[xlo];
            long long cB = 0, sB = 0;
            int cap = min(dhi + 1, Du + 1);
            if (cap >= dlo + 1) {
                int xc = ancAt(RR, cap);
                cB = cntR[xc] - cntR[xlo];
                sB = sumR[xc] - sumR[xlo];
            }
            long long sumDepW = s2 - c2;
            long long sumLca = (sB - cB) + (c2 - cB) * (long long)Du;
            ans += c2 * (long long)dep[u] + sumDepW - 2LL * sumLca + c2;
        }
    }

    // 若 u 被某个覆盖点 v 包含，则 v 的贡献多算了 2（ql/qr 用的是精确距离，不用改）
    if (Lv[u] >= l && Rv[u] <= r) {
        int a = highestInside(u, l, r);
        if (a != ql && a != qr) ans -= 2;
    }
    return ans;
}

int main() {
    inN = (int)fread(inbuf, 1, BUFSZ, stdin);
    n = readInt();
    N = 2 * n - 1;
    for (int i = 0; i < n - 1; ++i) mvals[i] = readInt();

    // 先序建树（左右孩子依次入栈，左先弹出）
    int top = 0, cnt = 0, mi = 0;
    stLo[0] = 1; stHi[0] = n; stPar[0] = 0; top = 1;
    while (top > 0) {
        --top;
        int lo = stLo[top], hi = stHi[top], p = stPar[top];
        ++cnt;
        Lv[cnt] = lo; Rv[cnt] = hi; par[cnt] = p;
        if (p) { if (!lch[p]) lch[p] = cnt; else rch[p] = cnt; }
        if (lo == hi) { leafOf[lo] = cnt; continue; }
        int mid = mvals[mi++];
        stLo[top] = mid + 1; stHi[top] = hi; stPar[top] = cnt; ++top;
        stLo[top] = lo;      stHi[top] = mid; stPar[top] = cnt; ++top;
    }

    // 先序编号 => par[v] < v，一遍扫出 dep / 倍增 / 前缀
    dep[1] = 0; up[0][1] = 1;
    for (int v = 1; v <= N; ++v) {
        if (v > 1) {
            dep[v] = dep[par[v]] + 1;
            up[0][v] = par[v];
        }
        for (int k = 1; k < LOG; ++k) up[k][v] = up[k - 1][up[k - 1][v]];
        if (v > 1) {
            int p = par[v];
            bool isL = (lch[p] == v);
            cntL[v] = cntL[p] + (isL ? 1 : 0);
            sumL[v] = sumL[p] + (isL ? dep[v] : 0);
            cntR[v] = cntR[p] + (isL ? 0 : 1);
            sumR[v] = sumR[p] + (isL ? 0 : dep[v]);
        }
    }

    int m = readInt();
    static char outbuf[1 << 22];
    int op = 0;
    for (int i = 0; i < m; ++i) {
        int u = readInt(), l = readInt(), r = readInt();
        long long a = query(u, l, r);
        char tmp[24]; int t = 0;
        if (a == 0) tmp[t++] = '0';
        while (a > 0) { tmp[t++] = char('0' + a % 10); a /= 10; }
        if (op + t + 2 > (int)sizeof(outbuf)) { fwrite(outbuf, 1, op, stdout); op = 0; }
        while (t > 0) outbuf[op++] = tmp[--t];
        outbuf[op++] = '\n';
    }
    fwrite(outbuf, 1, op, stdout);
    return 0;
}
