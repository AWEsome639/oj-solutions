// UOJ #576 【ULR #1】服务器调度
// 标准 IO，普通 main。n,q <= 2e5, 2m <= n, len_i <= 200, fa_i < i, TL 2s / ML 512MB
//
// 模型（先证明再写码）：
//   delay(u) = sum_{k=1..m} max_{val_v=k} dis(u,v)
//   对每个颜色 k，取其点集的直径端点 (a_k,b_k)，则
//       max_{v in S_k} dis(u,v) = max(dis(u,a_k), dis(u,b_k))          (树上经典引理)
//   于是 delay(u) = sum_k max(dis(u,a_k), dis(u,b_k)).
//
//   单色贡献：设 D=dis(a,b)，X=floor(D/2)，取路径 a->b 上离 a 最远且距离 <= X 的点 p，
//   q 为 p 之后的那个点（w=dis(p,q)）。去掉边 (p,q) 后树分成 C_p、C_q。
//     · 若 2*dp == D （p 正好是中点）：任意 x，max(dis(x,a),dis(x,b)) = dis(x,p) + D/2
//       贡献 = sum_{x in subtree(u)} dis(x,p) + |subtree(u)| * D/2
//     · 否则中点在边 (p,q) 内部：x in C_p 时 max = dis(x,p)+dis(p,b)；
//                             x in C_q 时 max = dis(x,q)+dis(q,a)
//       记 cnt=|subtree(u) ∩ C_p|，利用 x in C_p 有 dis(x,q)=dis(x,p)+w 消去未知项：
//       贡献 = cnt*(D-dp-w) + sum_{x in subtree(u)} dis(x,q) + (|subtree(u)|-cnt)*(dp+w)
//   两者都只需要 O(1) 次
//       Q(u,y) = sum_{x in subtree(u)} dis(x,y)
//   而 Q(u,y) 可由 S(子树内到自身距离和)、TD(全树到该点距离和)、size、dis 在 O(1) 内得到：
//       y 不在 subtree(u): Q = S[u] + size[u]*dis(u,y)
//       y 在     subtree(u): Q = TD[y] - [ (TD[u]-S[u]) + (n-size[u])*dis(u,y) ]
//
// 复杂度：每次询问 O(m)（外加脏颜色的直径重建）；每次修改 O(1)+重建脏颜色。
// 覆盖面：子任务 1(n,q<=200)、子任务 2(n,q<=2000)。不是 100 分解（见 uoj-576.md）。
//
// 约束：main 只读 stdin；超限 abort()；不使用本地计时预测线上。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 200005;
static const int MAXLOG = 19;   // 2^19 = 524288 >= 2*n
static const int NB = 1 << 22;

static int n, m, q;
static int fav[MAXN], wtv[MAXN], szn[MAXN];
static ll dep[MAXN], S[MAXN], TDv[MAXN];
static int head_[MAXN], nxt_[MAXN], to_[MAXN], ecnt;
static int upb[MAXLOG][MAXN];
static int tin[MAXN], toutv[MAXN];
static int eu[2 * MAXN], euN, firstp[MAXN];
static int stb[MAXLOG][2 * MAXN], lg2_[2 * MAXN];

// ---------- 快速输入 ----------
static char ibuf[NB];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, NB, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int rdInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c < 0) return -1; c = gc(); }
    int s = 1; if (c == '-') { s = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}
static char obuf[NB];
static int opos = 0;
static inline void wc(char c) { if (opos == NB) { fwrite(obuf, 1, opos, stdout); opos = 0; } obuf[opos++] = c; }
static inline void wLL(ll x) {
    if (x == 0) { wc('0'); wc('\n'); return; }
    char t[24]; int k = 0;
    while (x > 0) { t[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) wc(t[--k]);
    wc('\n');
}

// ---------- LCA / 距离 ----------
static inline int lcaQ(int a, int b) {
    if (a == b) return a;
    int l = firstp[a], r = firstp[b];
    if (l > r) { int t = l; l = r; r = t; }
    int k = lg2_[r - l + 1];
    int x = stb[k][l], y = stb[k][r - (1 << k) + 1];
    return dep[x] < dep[y] ? x : y;
}
static inline ll dis(int a, int b) {
    int l = lcaQ(a, b);
    return dep[a] + dep[b] - 2 * dep[l];
}
static inline bool isAnc(int x, int y) {   // x 是 y 的祖先(含自身)
    return tin[x] <= tin[y] && toutv[y] <= toutv[x];
}
// Q(u,y) = sum_{x in subtree(u)} dis(x,y)
static inline ll Qsum(int u, int y) {
    if (!isAnc(u, y)) return S[u] + (ll)szn[u] * dis(u, y);
    return TDv[y] - ((TDv[u] - S[u]) + (ll)(n - szn[u]) * dis(u, y));
}
// |subtree(u) ∩ subtree(p)|
static inline ll cntSub(int u, int p) {
    if (isAnc(p, u)) return szn[u];
    if (isAnc(u, p)) return szn[p];
    return 0;
}

// ---------- 颜色结构 ----------
static int *cbeg[MAXN], csize[MAXN], ccap[MAXN];
static int valv[MAXN], posv[MAXN];
static int ea[MAXN], eb[MAXN];
static bool dirty[MAXN];

static inline void cpush(int k, int v) {
    if (csize[k] == ccap[k]) {
        ccap[k] = ccap[k] ? ccap[k] * 2 : 2;
        cbeg[k] = (int *)realloc(cbeg[k], sizeof(int) * ccap[k]);
        if (!cbeg[k]) abort();
    }
    cbeg[k][csize[k]++] = v;
}

static void rebuildColor(int k) {
    int *v = cbeg[k], cnt = csize[k];
    if (cnt == 0) abort();                 // 题面保证每颜色非空
    int a0 = v[0], A = a0; ll best = -1;
    for (int i = 0; i < cnt; i++) { ll d = dis(a0, v[i]); if (d > best) { best = d; A = v[i]; } }
    int B = A; best = -1;
    for (int i = 0; i < cnt; i++) { ll d = dis(A, v[i]); if (d > best) { best = d; B = v[i]; } }
    ea[k] = A; eb[k] = B;
    dirty[k] = false;
}

// 单颜色对 subtree(u) 的贡献
static inline ll contrib(int k, int u) {
    int a = ea[k], b = eb[k];
    ll D = dis(a, b);
    if (D == 0) return Qsum(u, a);          // 单点颜色
    ll X = D >> 1;
    int l = lcaQ(a, b);
    ll da = dep[a] - dep[l];
    int p; bool down;                       // down: p 在 l->b 下行段（朝 b 是向下走）
    if (X < da) {                           // 目标点在 a -> l 的上行段
        ll T = dep[a] - X;
        int cur = a;
        for (int j = MAXLOG - 1; j >= 0; j--) { int u2 = upb[j][cur]; if (u2 && dep[u2] >= T) cur = u2; }
        p = cur; down = false;
    } else {                                // 目标点在 l -> b 的下行段
        ll Y = D - X;                       // 离 b 的距离上界
        ll T = dep[b] - Y;
        int cur = b;
        for (int j = MAXLOG - 1; j >= 0; j--) { int u2 = upb[j][cur]; if (u2 && dep[u2] > T) cur = u2; }
        p = fav[cur];                       // cur 之上最近的 depth<=T 的点
        if (p == 0) abort();                // 不应发生（越界即停）
        down = true;
    }
    ll dp = dis(a, p);
    if (2 * dp == D) {                      // p 恰为中点：所有 x 都有 max = dis(x,p)+D/2
        return Qsum(u, p) + (ll)szn[u] * X;
    }
    if (2 * dp > D) abort();                // p 必须是离 a 最远且 <= X 的点
    int qq; ll w;
    if (!down) {                            // 朝 b 是向上：q = fa[p]
        qq = fav[p]; w = dep[p] - dep[qq];
    } else {                                // 朝 b 是向下：q = p 朝 b 的子节点
        int cur = b; ll T = dep[p];
        for (int j = MAXLOG - 1; j >= 0; j--) { int u2 = upb[j][cur]; if (u2 && dep[u2] > T) cur = u2; }
        qq = cur; w = dep[qq] - dep[p];
    }
    ll cnt;
    if (qq == fav[p]) cnt = cntSub(u, p);              // C_p = subtree(p)
    else cnt = szn[u] - cntSub(u, qq);                 // C_p = T - subtree(q)
    ll res = cnt * (D - dp - w) + Qsum(u, qq) + (ll)(szn[u] - cnt) * (dp + w);
    return res;
}

int main() {
    n = rdInt(); m = rdInt(); q = rdInt();
    if (n < 1 || n > 200000 || m < 1 || 2 * m > n || q < 0 || q > 200000) abort();  // 超限即停
    for (int i = 1; i <= n; i++) { valv[i] = rdInt(); if (valv[i] < 1 || valv[i] > m) abort(); }
    ecnt = 0;
    for (int i = 1; i <= n; i++) { head_[i] = -1; }
    for (int v = 2; v <= n; v++) {
        int f = rdInt();
        if (f < 1 || f >= v) abort();
        fav[v] = f;
        nxt_[ecnt] = head_[f]; to_[ecnt] = v; head_[f] = ecnt++;
    }
    for (int v = 2; v <= n; v++) { wtv[v] = rdInt(); if (wtv[v] < 1 || wtv[v] > 200) abort(); }
    // 加权深度（fa[v] < v，正向即可）
    dep[1] = 0;
    for (int v = 2; v <= n; v++) dep[v] = dep[fav[v]] + wtv[v];
    // 迭代 DFS：tin/tout + Euler 环游
    {
        static int vst[MAXN], curE[MAXN];
        int sp = 0, timer = 0;
        for (int v = 1; v <= n; v++) curE[v] = head_[v];
        vst[sp++] = 1; tin[1] = ++timer; firstp[1] = euN; eu[euN++] = 1;
        while (sp > 0) {
            int v = vst[sp - 1];
            int e = curE[v];
            if (e != -1) {
                curE[v] = nxt_[e];
                int c = to_[e];
                tin[c] = ++timer; firstp[c] = euN; eu[euN++] = c;
                vst[sp++] = c;
            } else {
                toutv[v] = timer;
                sp--;
                if (sp > 0) eu[euN++] = vst[sp - 1];
            }
        }
        if (euN != 2 * n - 1) abort();
    }
    // 子树大小 / S / TD（fa[v] < v：正序、逆序各一遍即可）
    for (int v = 1; v <= n; v++) szn[v] = 1;
    for (int v = n; v >= 2; v--) szn[fav[v]] += szn[v];
    for (int v = 1; v <= n; v++) S[v] = 0;
    for (int v = n; v >= 2; v--) S[fav[v]] += S[v] + (ll)szn[v] * wtv[v];
    {
        ll sum = 0;
        for (int v = 1; v <= n; v++) sum += dep[v];
        TDv[1] = sum;
        for (int v = 2; v <= n; v++) TDv[v] = TDv[fav[v]] + (ll)(n - 2 * szn[v]) * wtv[v];
    }
    // 倍增 + RMQ
    for (int j = 0; j < MAXLOG; j++) upb[j][1] = 0;
    for (int v = 2; v <= n; v++) upb[0][v] = fav[v];
    upb[0][1] = 0;
    for (int j = 1; j < MAXLOG; j++)
        for (int v = 1; v <= n; v++) upb[j][v] = upb[j - 1][upb[j - 1][v]];
    lg2_[1] = 0;
    for (int i = 2; i <= euN; i++) lg2_[i] = lg2_[i >> 1] + 1;
    for (int i = 0; i < euN; i++) stb[0][i] = eu[i];
    for (int k = 1; k < MAXLOG; k++) {
        int len = 1 << k, half = len >> 1, lim = euN - len;
        for (int i = 0; i <= lim; i++) {
            int x = stb[k - 1][i], y = stb[k - 1][i + half];
            stb[k][i] = (dep[x] <= dep[y]) ? x : y;
        }
    }
    // 颜色容器
    for (int k = 1; k <= m; k++) { cbeg[k] = NULL; csize[k] = ccap[k] = 0; }
    for (int v = 1; v <= n; v++) { posv[v] = csize[valv[v]]; cpush(valv[v], v); }
    for (int k = 1; k <= m; k++) { dirty[k] = true; ea[k] = eb[k] = 0; }
    for (int k = 1; k <= m; k++) rebuildColor(k);

    for (int i = 0; i < q; i++) {
        int opt = rdInt();
        if (opt == 1) {
            int u = rdInt(), v = rdInt();
            if (u < 1 || u > n || v < 1 || v > m) abort();
            int old = valv[u];
            if (old != v) {
                int p0 = posv[u];
                int last = cbeg[old][--csize[old]];
                cbeg[old][p0] = last; posv[last] = p0;
                if (csize[old] == 0) abort();       // 题面保证每组至少一个
                valv[u] = v;
                posv[u] = csize[v];
                cpush(v, u);
                dirty[old] = dirty[v] = true;
            }
        } else if (opt == 2) {
            int u = rdInt();
            if (u < 1 || u > n) abort();
            ll ans = 0;
            for (int k = 1; k <= m; k++) {
                if (dirty[k]) rebuildColor(k);
                ans += contrib(k, u);
            }
            wLL(ans);
        } else abort();
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
