// UOJ #347 【WC2018】通道
// 三棵生成树（同一顶点集），求 max_{a,b} dist1(a,b)+dist2(a,b)+dist3(a,b)
//
// 做法：
//  1) 树1 重建成最大度 3 的二叉树（插入权 0 的虚拟点，距离不变），做边分治。
//     每个分治块取一条平衡边 e=(p,x) 把块分成 A/B 两侧，
//     对 y 在本侧记 d1[y]=dist1(y, 本侧割边端点)，则跨侧点对满足
//     dist1(a,b)=d1[a]+d1[b]+w_e（w_e 为常数项）。
//  2) 于是每层化为子问题：
//       max_{a in A, b in B} d1[a]+d1[b]+dist2(a,b)+dist3(a,b)
//     在树2 上建 A∪B 的虚树做自底向上 DP。令 U[x]=d1[x]+dep2[x]，
//     对 lca2(a,b)=v 的点对，值 = U[a]+U[b]+dist3(a,b)-2*dep2[v]。
//  3) 对「树3 度量 + 端点权 U」：等价于给每个点 x 接一条长 U[x] 的悬挂边后的纯距离，
//     故「集合的直径端点（1~2 个）足以给出跨集合最大值」的引理成立。
//     每个虚树节点维护 (A 侧直径端点对) 与 (B 侧直径端点对)，边合并边取跨侧最大值。
// 复杂度 O(n log^2 n)，LCA 为 O(1)（Euler tour + 稀疏表）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
static const ll NEG = -(ll)4e18;

// ---------------- 快速读入 ----------------
static inline int gc() {
    static char b[1 << 16];
    static int p = 0, q = 0;
    if (p == q) { q = (int)fread(b, 1, 1 << 16, stdin); p = 0; if (q <= 0) return -1; }
    return b[p++];
}
static inline ll readLL() {
    int c = gc();
    while (c > 0 && c != '-' && (c < '0' || c > '9')) c = gc();
    bool ng = false;
    if (c == '-') { ng = true; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return ng ? -x : x;
}

// ---------------- O(1) LCA ----------------
struct Tree {
    int n, ec;
    vector<int> head, to, nxt;
    vector<ll> wt, dep;
    vector<int> hd;              // 跳数深度（RMQ 用；w 可为 0，不能用加权 dep 当键）
    vector<int> tin, tout, first, euler, lg;
    vector<vector<int> > sp;
    int timer;
    void init(int n_) {
        n = n_; int m = 2 * (n > 1 ? n - 1 : 1) + 4;
        head.assign(n, -1); to.assign(m, 0); nxt.assign(m, 0); wt.assign(m, 0); ec = 0;
    }
    void add(int u, int v, ll w) { to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++; }
    void build() {
        dep.assign(n, 0); hd.assign(n, 0); tin.assign(n, 0); tout.assign(n, 0); first.assign(n, 0);
        timer = 0; euler.clear(); euler.reserve(2 * n);
        vector<int> par(n, -1), it(n, 0), st;
        st.reserve(n);
        for (int i = 0; i < n; i++) it[i] = head[i];
        first[0] = 0; euler.push_back(0); tin[0] = timer++; par[0] = -2;
        st.push_back(0);
        while (!st.empty()) {
            int u = st.back();
            int &e = it[u];
            if (e != -1) {
                int ei = e; e = nxt[ei];
                int v = to[ei];
                if (v == par[u]) continue;
                par[v] = u; dep[v] = dep[u] + wt[ei]; hd[v] = hd[u] + 1;
                tin[v] = timer++;
                first[v] = (int)euler.size();
                euler.push_back(v);
                st.push_back(v);
            } else {
                tout[u] = timer;
                st.pop_back();
                if (!st.empty()) euler.push_back(st.back());
            }
        }
        int L = (int)euler.size();
        lg.assign(L + 1, 0);
        for (int i = 2; i <= L; i++) lg[i] = lg[i >> 1] + 1;
        int K = lg[L] + 1;
        sp.assign(K, vector<int>());
        sp[0] = euler;
        for (int k = 1; k < K; k++) {
            int half = 1 << (k - 1), len = L - (1 << k) + 1;
            if (len <= 0) { sp[k].clear(); continue; }
            sp[k].resize(len);
            for (int i = 0; i < len; i++) {
                int a = sp[k - 1][i], b = sp[k - 1][i + half];
                sp[k][i] = (hd[a] <= hd[b]) ? a : b;
            }
        }
    }
    inline int lca(int u, int v) const {
        int l = first[u], r = first[v];
        if (l > r) { int t = l; l = r; r = t; }
        int k = lg[r - l + 1];
        int a = sp[k][l], b = sp[k][r - (1 << k) + 1];
        return hd[a] <= hd[b] ? a : b;
    }
};

static int N;
static Tree T2, T3;

// ---------------- 树1：读入 + 重建 ----------------
static vector<int> h1, t1, n1;
static vector<ll> w1;
static int ec1;
static inline void add1(int u, int v, ll w) {
    t1[ec1] = v; w1[ec1] = w; n1[ec1] = h1[u]; h1[u] = ec1++;
}
static vector<int> rH, rT, rN;
static vector<ll> rW;
static inline void radd(int u, int v, ll w) {
    rT.push_back(v); rW.push_back(w); rN.push_back(rH[u]);
    rH[u] = (int)rT.size() - 1;
}
static int RN;

// 工作数组
static vector<int> compStamp, szR, parC, parD, itC, tinC, toutC, ordC, stkC;
static vector<ll> distC;
static int stampCnt = 0;

static vector<int> lab, rA1, rA2, rB1, rB2, parV, ptsBuf, nodesBuf, stkBuf;
static vector<ll> d1v, U;

static inline ll q3(int x, int y) {   // U[x]+U[y]+dist3(x,y)
    return U[x] + U[y] + T3.dep[x] + T3.dep[y] - 2 * T3.dep[T3.lca(x, y)];
}
static inline ll crossAB(int a1, int a2, int b1, int b2) {
    ll r = NEG;
    if (a1 >= 0) {
        if (b1 >= 0) { ll v = q3(a1, b1); if (v > r) r = v; }
        if (b2 >= 0) { ll v = q3(a1, b2); if (v > r) r = v; }
    }
    if (a2 >= 0) {
        if (b1 >= 0) { ll v = q3(a2, b1); if (v > r) r = v; }
        if (b2 >= 0) { ll v = q3(a2, b2); if (v > r) r = v; }
    }
    return r;
}
static inline void mergePair(int &x1, int &x2, int y1, int y2) {
    if (y1 < 0) return;
    int c[4], k = 0;
    if (x1 >= 0) c[k++] = x1;
    if (x2 >= 0) c[k++] = x2;
    if (y1 >= 0) c[k++] = y1;
    if (y2 >= 0) c[k++] = y2;
    if (k <= 1) { x1 = c[0]; x2 = -1; return; }
    ll bv = NEG; int bx = c[0], by = c[1];
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            ll v = q3(c[i], c[j]);
            if (v > bv) { bv = v; bx = c[i]; by = c[j]; }
        }
    x1 = bx; x2 = by;
}

// 子问题：A 侧点集 Apt 与 B 侧点集 Bpt（真实点），d1v 已就绪
static ll solveTask(const vector<int> &Apt, const vector<int> &Bpt) {
    int na = (int)Apt.size(), nb = (int)Bpt.size();
    if (na == 0 || nb == 0) return NEG;
    ptsBuf.clear();
    ptsBuf.reserve(na + nb);
    for (int i = 0; i < na; i++) { int x = Apt[i]; lab[x] = 1; U[x] = d1v[x] + T2.dep[x]; ptsBuf.push_back(x); }
    for (int i = 0; i < nb; i++) { int x = Bpt[i]; lab[x] = 2; U[x] = d1v[x] + T2.dep[x]; ptsBuf.push_back(x); }
    const vector<int> &tin2 = T2.tin;
    sort(ptsBuf.begin(), ptsBuf.end(), [&tin2](int a, int b) { return tin2[a] < tin2[b]; });
    nodesBuf = ptsBuf;
    nodesBuf.reserve(2 * ptsBuf.size());
    for (size_t i = 1; i < ptsBuf.size(); i++) nodesBuf.push_back(T2.lca(ptsBuf[i - 1], ptsBuf[i]));
    sort(nodesBuf.begin(), nodesBuf.end(), [&tin2](int a, int b) { return tin2[a] < tin2[b]; });
    nodesBuf.erase(unique(nodesBuf.begin(), nodesBuf.end()), nodesBuf.end());

    int m = (int)nodesBuf.size();
    stkBuf.clear();
    for (int i = 0; i < m; i++) {
        int v = nodesBuf[i];
        while (!stkBuf.empty()) {
            int u = stkBuf.back();
            if (T2.tin[u] <= T2.tin[v] && T2.tout[v] <= T2.tout[u]) break;
            stkBuf.pop_back();
        }
        parV[v] = stkBuf.empty() ? -1 : stkBuf.back();
        stkBuf.push_back(v);
        if (lab[v] == 1) { rA1[v] = v; rA2[v] = -1; rB1[v] = -1; rB2[v] = -1; }
        else if (lab[v] == 2) { rB1[v] = v; rB2[v] = -1; rA1[v] = -1; rA2[v] = -1; }
        else { rA1[v] = rA2[v] = rB1[v] = rB2[v] = -1; }
    }
    ll best = NEG;
    for (int i = m - 1; i >= 0; i--) {
        int v = nodesBuf[i], p = parV[v];
        if (p < 0) continue;
        ll c1 = crossAB(rA1[v], rA2[v], rB1[p], rB2[p]);
        ll c2 = crossAB(rB1[v], rB2[v], rA1[p], rA2[p]);
        ll c = c1 > c2 ? c1 : c2;
        if (c > NEG / 2) { ll val = c - 2 * T2.dep[p]; if (val > best) best = val; }
        mergePair(rA1[p], rA2[p], rA1[v], rA2[v]);
        mergePair(rB1[p], rB2[p], rB1[v], rB2[v]);
        rA1[v] = rA2[v] = rB1[v] = rB2[v] = -1;
    }
    for (int i = 0; i < na; i++) lab[Apt[i]] = 0;
    for (int i = 0; i < nb; i++) lab[Bpt[i]] = 0;
    return best;
}

static ll ANS = 0;

// 一次组件内 DFS（先序 ordC），distC 为到 root 的距离
static void dfsComp(int root, int stamp) {
    ordC.clear();
    parD[root] = -1;
    distC[root] = 0;
    itC[root] = rH[root];
    stkC.clear(); stkC.push_back(root); ordC.push_back(root);
    while (!stkC.empty()) {
        int u = stkC.back();
        int &e = itC[u];
        if (e != -1) {
            int ei = e; e = rN[ei];
            int v = rT[ei];
            if (compStamp[v] != stamp) continue;
            if (v == parD[u]) continue;
            parD[v] = u;
            distC[v] = distC[u] + rW[ei];
            itC[v] = rH[v];
            ordC.push_back(v);
            stkC.push_back(v);
        } else stkC.pop_back();
    }
}

static void solveComp(vector<int> verts) {
    int root = verts[0];
    ++stampCnt;
    for (size_t i = 0; i < verts.size(); i++) compStamp[verts[i]] = stampCnt;
    int stamp = stampCnt;
    // pass1：求父子与真实点子树大小
    dfsComp(root, stamp);
    // szR[v] = 子树内真实点个数：先各自置初值，再由深到浅累加到父亲
    {
        int L0 = (int)ordC.size();
        for (int i = 0; i < L0; i++) { int v = ordC[i]; szR[v] = (v < N) ? 1 : 0; }
        for (int i = L0 - 1; i >= 1; i--) {
            int v = ordC[i];
            if (parD[v] >= 0) szR[parD[v]] += szR[v];
        }
    }
    int m = szR[root];
    if (m <= 1) return;
    // 选平衡割边
    int x = -1, bestBal = 0x3f3f3f3f;
    ll bw = 0;
    for (int i = 1; i < (int)ordC.size(); i++) {
        int v = ordC[i];
        int s = szR[v];
        if (s <= 0 || s >= m) continue;
        int bal = max(s, m - s);
        if (bal < bestBal) { bestBal = bal; x = v; }
    }
    if (x < 0) return;
    int p = parD[x];
    for (int e = rH[p]; e != -1; e = rN[e]) if (rT[e] == x) { bw = rW[e]; break; }
    // pass2：以 p 为根重新 DFS，得 distP 与先序（子树连续）
    dfsComp(p, stamp);
    int L = (int)ordC.size();
    for (int i = 0; i < L; i++) tinC[ordC[i]] = i;
    // tout（子树右端，开区间）
    for (int i = 0; i < L; i++) toutC[ordC[i]] = tinC[ordC[i]] + 1;
    for (int i = L - 1; i >= 0; i--) {
        int v = ordC[i];
        if (parD[v] >= 0 && toutC[v] > toutC[parD[v]]) toutC[parD[v]] = toutC[v];
    }
    int lx = tinC[x], rx = toutC[x];
    ll dx = distC[x];
    // 填 d1 并收集两侧真实点
    vector<int> Apt, Bpt;
    Apt.reserve(L); Bpt.reserve(L);
    for (int i = 0; i < L; i++) {
        int v = ordC[i];
        if (v >= N) continue;
        if (i >= lx && i < rx) { d1v[v] = distC[v] - dx; Bpt.push_back(v); }
        else { d1v[v] = distC[v]; Apt.push_back(v); }
    }
    ll sub = solveTask(Apt, Bpt);
    if (sub > NEG / 2) { ll val = sub + bw; if (val > ANS) ANS = val; }
    // 递归两侧
    vector<int> vA, vB;
    vA.reserve(L); vB.reserve(L);
    for (int i = 0; i < L; i++) {
        if (i >= lx && i < rx) vB.push_back(ordC[i]);
        else vA.push_back(ordC[i]);
    }
    if ((int)vA.size() > 1) solveComp(std::move(vA));
    if ((int)vB.size() > 1) solveComp(std::move(vB));
}

int main() {
    N = (int)readLL();
    // 树1
    h1.assign(N, -1);
    t1.assign(2 * (N > 1 ? N - 1 : 1) + 4, 0);
    n1.assign(2 * (N > 1 ? N - 1 : 1) + 4, 0);
    w1.assign(2 * (N > 1 ? N - 1 : 1) + 4, 0);
    ec1 = 0;
    for (int i = 0; i < N - 1; i++) {
        int u = (int)readLL(), v = (int)readLL(); ll w = readLL();
        --u; --v;
        add1(u, v, w); add1(v, u, w);
    }
    T2.init(N); T3.init(N);
    for (int i = 0; i < N - 1; i++) {
        int u = (int)readLL(), v = (int)readLL(); ll w = readLL();
        --u; --v; T2.add(u, v, w); T2.add(v, u, w);
    }
    for (int i = 0; i < N - 1; i++) {
        int u = (int)readLL(), v = (int)readLL(); ll w = readLL();
        --u; --v; T3.add(u, v, w); T3.add(v, u, w);
    }
    T2.build(); T3.build();

    // 重建树1：根 0 BFS 定向后，把多孩子节点拆成虚拟点链（每点最多 2 个孩子）
    {
        vector<int> par(N, -1), q;
        vector<ll> pw(N, 0);
        q.reserve(N); q.push_back(0); par[0] = -2;
        for (size_t i = 0; i < q.size(); i++) {
            int u = q[i];
            for (int e = h1[u]; e != -1; e = n1[e]) {
                int v = t1[e];
                if (par[v] != -1) continue;
                par[v] = u; pw[v] = w1[e]; q.push_back(v);
            }
        }
        rH.assign(N, -1); rT.clear(); rN.clear(); rW.clear();
        rT.reserve(2 * N + 4); rN.reserve(2 * N + 4); rW.reserve(2 * N + 4);
        // 孩子按 BFS 顺序即可；用度数统计后连边
        vector<int> childStart(N + 1, 0), childCnt(N, 0);
        for (int v = 1; v < N; v++) childCnt[par[v]]++;
        // 按父分组的孩子列表（用邻接表顺序自然生成）
        vector<vector<int> > ch(N);
        for (int v = 1; v < N; v++) ch[par[v]].push_back(v);
        for (int u = 0; u < N; u++) {
            int slots = (u == 0) ? 3 : 2;
            int cur = u;
            for (size_t k = 0; k < ch[u].size(); k++) {
                int c = ch[u][k];
                if (slots == 0) {
                    int d = (int)rH.size();
                    rH.push_back(-1);
                    radd(cur, d, 0); radd(d, cur, 0);
                    cur = d; slots = 2;
                }
                radd(cur, c, pw[c]); radd(c, cur, pw[c]);
                slots--;
            }
        }
        RN = (int)rH.size();
    }
    // 工作数组
    compStamp.assign(RN, 0); szR.assign(RN, 0); parC.assign(RN, -1);
    parD.assign(RN, -1); itC.assign(RN, 0); tinC.assign(RN, 0); toutC.assign(RN, 0);
    distC.assign(RN, 0); ordC.reserve(RN); stkC.reserve(RN);
    lab.assign(N, 0); rA1.assign(N, -1); rA2.assign(N, -1); rB1.assign(N, -1); rB2.assign(N, -1);
    parV.assign(N, -1); d1v.assign(N, 0); U.assign(N, 0);
    ptsBuf.reserve(N); nodesBuf.reserve(2 * N); stkBuf.reserve(N);

    vector<int> all(RN);
    for (int i = 0; i < RN; i++) all[i] = i;
    solveComp(std::move(all));
    if (ANS < 0) ANS = 0;
    printf("%lld\n", ANS);
    return 0;
}
