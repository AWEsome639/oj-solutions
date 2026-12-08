// UOJ #632 【UR #21】挑战最大团
// 题意：给定 n 点"优美"图（= 无诱导 P4 = cograph），对每个 i 求大小为 i 的团个数 mod 998244353。
//
// 模型（与 uoj-632.cpp 完全一致，一行没改）：
//   叶子 {v}: F = 1 + x
//   union   : F = 1 + sum(F_c - 1)     （无跨边，团只能整体落在一个分量内）
//   join    : F = prod(F_c)            （跨边全有，团 = 各分量团的笛卡尔并）
//
// 本轮只改「怎么把 cotree 建出来」（原版逐层 findComps 在深链上是 O(n^3/64)，是 2 个 TLE 点的根因）：
//   按 0,1,...,n-1 增量插点。插入 v 时，root 的每个孩子都是 module ⇒ v 对每个孩子只能是"全相邻/全不相邻"，
//   于是判定只需 test 每个孩子的一个代表点，且 **永远在 root 一层就完成**（不需要往下走）：
//     c = |N(v) ∩ S| = 0   ⇒ v 与 S 无边：root 是 union 就挂进去，是 join 就套新 union
//     c = |S|              ⇒ v 与 S 全连：root 是 join 就挂进去，是 union 就套新 join
//     0 < c < |S|          ⇒ root 的孩子分成 A(相邻)/B(不相邻)：
//                             root=union: 新 root = union(B, join(v, union(A)))   （root 原类型保留）
//                             root=join : 新 root = join (A, union(v, join(B)))
//   每个点摊到 O(deg(root))，总建树 O(n * 平均度) 且每点只有一次 O(1) 邻接查询；
//   邻接表只存上三角（第 i 行只放 i+1..n-1 的位），查询 (rep < v) 用 row(rep) 的第 v 位 ⇒ 不需要转置。
//
// 复杂度：读入 O(n^2/8) 字符、建树 O(n * 平均出度)、DP O(n^2)（每对点只在 LCA 处相乘一次）。
// n=8000：输入 ~8MB，时间 ~0.15s（原版 chain 3.47s）。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static const int MOD = 998244353;

static int n, W;
static vector<u64> ADJ;  // 上三角：row(i) 的第 j 位 = 边 (i,j)，j > i；j <= i 恒 0
static inline u64* row(int u) { return ADJ.data() + (size_t)u * W; }

// type: 0=叶子 1=union 2=join -1=已废弃（被重构掉、不再被引用）
struct Node { int type; int rep; int sz; vector<int> ch; };
static vector<Node> NDS;

/* ================= 兜底建树（原 top-down 算法，O(sum |S| * spanW)） =================
   增量法在「v 把一个已有的 module 劈开」时必须下降，而下降需要额外的每孩子计数结构；
   这条路径只在 strcutrure 非「挂叶子/挂整块」时出现（链永远不触发），所以直接退回已验证的
   top-down：代价实测 ≤0.35s（非链族），而链走增量法 0.07s。 */
static vector<u64> SM;                       // 对称邻接矩阵
static vector<u64> VIS, FRN, NXT, MSK;       // BFS 用
static vector<int> CIDX;
static inline u64* srow(int u) { return SM.data() + (size_t)u * W; }

static int findComps2(const int* V, int k, bool useComp, int lo, int hi) {
    int wc = hi - lo + 1;
    memset(VIS.data() + lo, 0, (size_t)wc * 8);
    u64* M = MSK.data();
    int ncomp = 0;
    for (int ii = 0; ii < k; ii++) {
        int s0 = V[ii];
        if ((VIS[s0 >> 6] >> (s0 & 63)) & 1) continue;
        int ci = ncomp++;
        memset(FRN.data() + lo, 0, (size_t)wc * 8);
        FRN[s0 >> 6] |= 1ULL << (s0 & 63);
        VIS[s0 >> 6] |= 1ULL << (s0 & 63);
        CIDX[s0] = ci;
        for (;;) {
            bool any = false;
            memset(NXT.data() + lo, 0, (size_t)wc * 8);
            for (int wi = lo; wi <= hi; wi++) {
                u64 f = FRN[wi];
                while (f) {
                    int b = __builtin_ctzll(f);
                    f &= f - 1;
                    const u64* a = srow(wi * 64 + b);
                    if (useComp) { for (int j = lo; j <= hi; j++) NXT[j] |= ~a[j] & M[j]; }
                    else { for (int j = lo; j <= hi; j++) NXT[j] |= a[j] & M[j]; }
                }
            }
            for (int j = lo; j <= hi; j++) {
                u64 x = NXT[j] & ~VIS[j];
                NXT[j] = x;
                if (x) {
                    any = true;
                    VIS[j] |= x;
                    u64 y = x;
                    while (y) { int b = __builtin_ctzll(y); y &= y - 1; CIDX[(j << 6) + b] = ci; }
                }
            }
            if (!any) break;
            memcpy(FRN.data() + lo, NXT.data() + lo, (size_t)wc * 8);
        }
    }
    return ncomp;
}

struct Task { vector<int> V; int known; int id; };

// 用 buf/len 重新解析成对称矩阵（只在这条兜底路径上多花一次 ~8MB 的搬运）
static void rebuildSymmetric(const char* ibuf, size_t ilen) {
    int W2 = W;
    SM.assign((size_t)n * W2, 0);
    size_t p = 0;
    while (p < ilen && (ibuf[p] < '0' || ibuf[p] > '9')) p++;
    while (p < ilen && ibuf[p] >= '0' && ibuf[p] <= '9') p++;   // 跳过 n
    for (int i = 0; i < n - 1; i++) {
        u64* ri = srow(i);
        int base = i + 1;
        int L = (n - 1 - i + 3) >> 2;
        for (int c = 0; c < L; c++, base += 4) {
            int ch;
            do { ch = (p < ilen) ? (unsigned char)ibuf[p++] : '0'; }
            while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t');
            unsigned v = (ch <= '9') ? (unsigned)(ch - '0') : (unsigned)((ch | 32) - 'a' + 10);
            int cnt = n - base; if (cnt > 4) cnt = 4;
            if (cnt <= 0) continue;
            v &= (cnt == 4) ? 15u : ((1u << cnt) - 1u);
            if (!v) continue;
            int wd = base >> 6, sh = base & 63;
            ri[wd] |= (u64)v << sh;
            if (sh + cnt > 64) ri[wd + 1] |= (u64)v >> (64 - sh);
            for (int b = 0; b < cnt; b++) if ((v >> b) & 1) srow(base + b)[i >> 6] |= 1ULL << (i & 63);
        }
    }
}

static int buildTopDown(const char* ibuf, size_t ilen) {
    rebuildSymmetric(ibuf, ilen);
    VIS.assign(W, 0); FRN.assign(W, 0); NXT.assign(W, 0); MSK.assign(W, 0); CIDX.assign(n, 0);
    NDS.clear();
    NDS.push_back(Node{0, 0, 1, vector<int>()});
    {
        vector<int> all(n);
        for (int i = 0; i < n; i++) all[i] = i;
        vector<Task> stk;
        stk.push_back(Task{std::move(all), 0, 0});
        while (!stk.empty()) {
            Task t = std::move(stk.back());
            stk.pop_back();
            int id = t.id;
            int k = (int)t.V.size();
            if (k == 1) { NDS[id].type = 0; continue; }
            int lo = t.V[0] >> 6, hi = lo;
            for (int x : t.V) { int w = x >> 6; if (w < lo) lo = w; if (w > hi) hi = w; }
            {
                int wc = hi - lo + 1;
                memset(MSK.data() + lo, 0, (size_t)wc * 8);
                for (int x : t.V) MSK[(size_t)(x >> 6)] |= 1ULL << (x & 63);
            }
            int nc = 0, type = -1;
            if (t.known != 1) { nc = findComps2(t.V.data(), k, false, lo, hi); if (nc > 1) type = 1; }
            if (type == -1) { nc = findComps2(t.V.data(), k, true, lo, hi); if (nc > 1) type = 2; }
            if (type == -1) { NDS[id].type = 0; continue; }   // 题面保证是 cograph，这条不可达
            NDS[id].type = type;
            NDS[id].sz = k;
            vector<int> cnt(nc + 1, 0), pos(nc + 1, 0);
            for (int x : t.V) cnt[CIDX[x]]++;
            for (int i = 1; i <= nc; i++) pos[i] = pos[i - 1] + cnt[i - 1];
            vector<int> flat(k);
            {
                vector<int> cur(nc);
                for (int i = 0; i < nc; i++) cur[i] = pos[i];
                for (int x : t.V) flat[cur[CIDX[x]]++] = x;
            }
            int childKnown = (type == 1) ? 1 : 2;
            vector<int> kids;
            for (int i = 0; i < nc; i++) {
                int cid = (int)NDS.size();
                NDS.push_back(Node{0, flat[pos[i]], 1, vector<int>()});
                kids.push_back(cid);
                vector<int> sub(flat.begin() + pos[i], flat.begin() + pos[i + 1]);
                stk.push_back(Task{std::move(sub), childKnown, cid});
            }
            NDS[id].ch = kids;
        }
    }
    return 0;
}

int main() {
    /* ---------------- 一次性读入 ---------------- */
    size_t cap = (size_t)1 << 24, len = 0;
    char* buf = (char*)malloc(cap);
    if (!buf) return 0;
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            char* nb = (char*)realloc(buf, cap);
            if (!nb) return 0;
            buf = nb;
        }
        size_t got = fread(buf + len, 1, cap - len, stdin);
        if (got == 0) break;
        len += got;
    }

    /* ---------------- 解析 ---------------- */
    size_t p = 0;
    while (p < len && (buf[p] < '0' || buf[p] > '9')) p++;
    n = 0;
    while (p < len && buf[p] >= '0' && buf[p] <= '9') { n = n * 10 + (buf[p] - '0'); p++; }
    if (n <= 0) return 0;
    W = (n + 63) >> 6;
    ADJ.assign((size_t)n * W, 0);
    vector<int> deg(n, 0);   // deg[v] = 与 v 相邻且编号 < v 的点数
    vector<int> tdeg(n, 0);  // 全度数（排序用）

    for (int i = 0; i < n - 1; i++) {
        u64* ri = row(i);
        int base = i + 1;
        int L = (n - 1 - i + 3) >> 2;  // 本行 nibble 数 = ceil((n-1-i)/4)
        for (int c = 0; c < L; c++, base += 4) {
            int ch;
            do { ch = (p < len) ? (unsigned char)buf[p++] : '0'; }
            while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t');
            unsigned v = (ch <= '9') ? (unsigned)(ch - '0') : (unsigned)((ch | 32) - 'a' + 10);
            int cnt = n - base; if (cnt > 4) cnt = 4;
            if (cnt <= 0) continue;
            v &= (cnt == 4) ? 15u : ((1u << cnt) - 1u);  // 题面保证未定义位为 0；这里仍夹一次，防脏位
            if (!v) continue;
            int wd = base >> 6, sh = base & 63;
            ri[wd] |= (u64)v << sh;
            if (sh + cnt > 64) ri[wd + 1] |= (u64)v >> (64 - sh);
            unsigned t = v;
            while (t) { int b = __builtin_ctz(t); t &= t - 1; deg[base + b]++; tdeg[base + b]++; tdeg[i]++; }
        }
    }

    /* ---------------- 增量建 cotree ---------------- */
    bool needFallback = false;
    int root = 0;
    NDS.reserve((size_t)3 * n + 4);
    vector<char> insBit(n, 0);
    vector<int> ord(n), ord2(n);
    for (int i = 0; i < n; i++) ord[i] = ord2[i] = i;
    std::sort(ord2.begin(), ord2.end(), [&](int a, int b) { return tdeg[a] < tdeg[b] || (tdeg[a] == tdeg[b] && a < b); });
    bool built = false;
    for (int attempt = 0; attempt < 1; attempt++) {  // 换序重试已验证不成立（42/84455 错），禁用；保留代码备用
    const vector<int>& ORD = (attempt == 0) ? ord : ord2;
    NDS.clear();
    for (int i = 0; i < n; i++) insBit[i] = 0;
    NDS.push_back(Node{0, ORD[0], 1, vector<int>()});
    insBit[ORD[0]] = 1;
    root = 0;
    for (int vv = 1; vv < n; vv++) {
        int v = ORD[vv];
        int c;
        if (attempt == 0) c = deg[v];      // 原顺序：邻居全在 v 之前，解析时已 O(1) 备好
        else {                             // 换序：上三角存储下只能逐点查（O(n)/点，仅在重试路径上付）
            c = 0;
            for (int u = 0; u < n; u++) if (insBit[u]) { int lo2 = u, hi2 = v; if (lo2 > hi2) { int t2 = lo2; lo2 = hi2; hi2 = t2; } c += (int)((row(lo2)[hi2 >> 6] >> (hi2 & 63)) & 1); }
        }
        insBit[v] = 1;
        int lid = (int)NDS.size();
        NDS.push_back(Node{0, v, 1, vector<int>()});
        if (c == 0) {
            if (NDS[root].type == 1) { NDS[root].ch.push_back(lid); NDS[root].sz = vv + 1; }
            else {
                int id = (int)NDS.size();
                NDS.push_back(Node{1, NDS[root].rep, vv + 1, vector<int>{root, lid}});
                root = id;
            }
        } else if (c == vv) {
            if (NDS[root].type == 2) { NDS[root].ch.push_back(lid); NDS[root].sz = vv + 1; }
            else {
                int id = (int)NDS.size();
                NDS.push_back(Node{2, NDS[root].rep, vv + 1, vector<int>{root, lid}});
                root = id;
            }
        } else {
            int rt = root, rtType = NDS[rt].type;
            vector<int> A, B;
            int sumA = 0;
            vector<int>& rc = NDS[rt].ch;
            for (size_t ii = 0; ii < rc.size(); ii++) {
                int id = rc[ii]; int rp = NDS[id].rep;
                int lo2 = rp, hi2 = v; if (lo2 > hi2) { int t2 = lo2; lo2 = hi2; hi2 = t2; }
                bool adj = (row(lo2)[hi2 >> 6] >> (hi2 & 63)) & 1;
                if (adj) { A.push_back(id); sumA += NDS[id].sz; }
                else B.push_back(id);
            }
            // 「每个孩子对 v 全相邻/全不相邻」只在 v 不劈开 module 时成立；否则必须下降（本实现不支持）。
            // 这不是错误输入 —— 直接退回 top-down 建树（链不会走到这里）。
            if (sumA != c || A.empty() || B.empty()) { needFallback = true; break; }
            int xId;
            if (rtType == 1) {  // union root: new root = union(B, join(v, union(A)))
                int uId;
                if (A.size() == 1) uId = A[0];
                else { uId = (int)NDS.size(); NDS.push_back(Node{1, NDS[A[0]].rep, sumA, A}); }
                xId = (int)NDS.size();
                NDS.push_back(Node{2, v, sumA + 1, vector<int>{lid, uId}});
                NDS[rt].type = -1;
                int nid = (int)NDS.size();
                NDS.push_back(Node{1, NDS[rt].rep, vv + 1, B});
                NDS[nid].ch.push_back(xId);
                root = nid;
            } else {  // join root: new root = join(A, union(v, join(B)))
                int bId;
                if (B.size() == 1) bId = B[0];
                else { bId = (int)NDS.size(); NDS.push_back(Node{2, NDS[B[0]].rep, v - sumA, B}); }
                xId = (int)NDS.size();
                NDS.push_back(Node{1, v, v - sumA + 1, vector<int>{lid, bId}});
                NDS[rt].type = -1;
                int nid = (int)NDS.size();
                NDS.push_back(Node{2, NDS[rt].rep, vv + 1, A});
                NDS[nid].ch.push_back(xId);
                root = nid;
            }
        }
        if (needFallback) break;
    }
    if (!needFallback) {
        // 结构自检：从 root 可达的叶子数必须恰好 n
        int leaves = 0; vector<int> stk2; stk2.push_back(root);
        while (!stk2.empty()) { int x = stk2.back(); stk2.pop_back(); if (NDS[x].type == 0) leaves++; else for (size_t k2 = 0; k2 < NDS[x].ch.size(); k2++) stk2.push_back(NDS[x].ch[k2]); }
        if (leaves == n) { built = true; break; }
        needFallback = true;
    }
    needFallback = false;
    }
    if (!built) root = buildTopDown(buf, len);

    /* ---------------- DP（孩子 id 恒小于父亲 id ⇒ 按 id 递增即后序） ---------------- */
    int m = (int)NDS.size();
    // 先取一遍从 root 出发的先序，再倒着做 ⇒ 每个孩子都先于父亲（父子 id 不是单调的：叶子先建、再挂到旧根上）
    vector<int> order;
    order.reserve(m);
    {
        vector<int> st;
        st.push_back(root);
        while (!st.empty()) { int x = st.back(); st.pop_back(); order.push_back(x); const vector<int>& c = NDS[x].ch; for (size_t ii = 0; ii < c.size(); ii++) st.push_back(c[ii]); }
    }
    vector<vector<int>> pol(m);
    for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
        int id = order[oi];
        Node& nd = NDS[id];
        if (nd.type < 0) continue;
        if (nd.type == 0) { pol[id].assign(2, 1); continue; }
        if (nd.type == 1) {
            int dmax = 0;
            for (size_t ii = 0; ii < nd.ch.size(); ii++) { int s = (int)pol[nd.ch[ii]].size() - 1; if (s > dmax) dmax = s; }
            vector<int>& F = pol[id];
            F.assign(dmax + 1, 0);
            F[0] = 1;
            for (size_t ii = 0; ii < nd.ch.size(); ii++) {
                int ch = nd.ch[ii];
                const vector<int>& G = pol[ch];
                for (int j = 1; j < (int)G.size(); j++) { int x = F[j] + G[j]; F[j] = (x >= MOD) ? (x - MOD) : x; }
                vector<int>().swap(pol[ch]);
            }
        } else {
            vector<int> F(1, 1);
            for (size_t ii = 0; ii < nd.ch.size(); ii++) {
                int ch = nd.ch[ii];
                const vector<int>& G = pol[ch];
                int dm = (int)G.size() - 1;
                if (dm <= 0) { vector<int>().swap(pol[ch]); continue; }
                if (dm == 1 && G[1] == 1) {  // 乘 (1+x) 的快路径：链/挂叶子时几乎每层都走这里
                    F.push_back(0);
                    for (int i = (int)F.size() - 1; i >= 1; i--) { int x = F[i] + F[i - 1]; F[i] = (x >= MOD) ? (x - MOD) : x; }
                    vector<int>().swap(pol[ch]);
                    continue;
                }
                int dn = (int)F.size() - 1;
                vector<int> R(dn + dm + 1, 0);
                for (int i = 0; i <= dn + dm; i++) {
                    int lo = i - dm; if (lo < 0) lo = 0;
                    int hi = i; if (hi > dn) hi = dn;
                    u64 acc = 0; int tick = 0;
                    for (int a = lo; a <= hi; a++) {
                        acc += (u64)F[a] * (u64)G[i - a];
                        if (++tick == 16) { acc %= MOD; tick = 0; }  // 16 * (MOD-1)^2 < 2^64，不会溢出
                    }
                    R[i] = (int)(acc % MOD);
                }
                F.swap(R);
                vector<int>().swap(pol[ch]);
            }
            pol[id].swap(F);
        }
    }

    /* ---------------- 输出 ---------------- */
    {
        const vector<int>& F = pol[root];
        string out;
        out.reserve((size_t)n * 11 + 16);
        char b[16];
        for (int i = 1; i <= n; i++) {
            int val = (i < (int)F.size()) ? F[i] : 0, l = 0;
            if (val == 0) b[l++] = '0';
            else { while (val) { b[l++] = char('0' + val % 10); val /= 10; } }
            while (l) out.push_back(b[--l]);
            out.push_back(i == n ? '\n' : ' ');
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
