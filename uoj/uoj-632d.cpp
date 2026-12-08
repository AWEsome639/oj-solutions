// UOJ #632 【UR #21】挑战最大团 — 第 4 轮
// 只换「怎么把 cotree 建出来」：从「按标号增量插点」换成「不依赖标号顺序的
// 剥极值点 (isolated / universal) + 分量分解」的 top-down 分解。
//
// 模型（与 uoj-632.cpp / b / c 一致，一行没动）：
//   叶子 {v}: F = 1 + x
//   union   : F = 1 + sum(F_c - 1)      （孩子之间无跨边）
//   join    : F = prod(F_c)             （孩子之间全跨边）
// 注意：DP 只要求「每个内部节点是合法 union / join」，不要求它是 canonical cotree ——
// 任意递归合法分解都能给出正确的团计数（union: 团不跨孩子；join: 团 = 各孩子团的并）。
//
// 关键：第 3 轮（uoj-632c.cpp）的增量插点在「标号被打乱的链」（pchain）上退化，
// 因为插入顺序与结构顺序无关；实测 3.24s → 3.31s 完全没有改善。
// 本轮改成与标号顺序无关的算法：
//   ① 在点集 S 里反复剥掉「度为 0（孤立）」或「度为 |S|-1（全连）」的点；
//      孤立点 ⇒ 外层 union，全连点 ⇒ 外层 join（这一步对 pchain 与 chain 完全等价！）
//   ② 剥不动了（S 里既无孤立也无全连点）⇒ 用 bitset BFS 求 G[S] 的连通分量；
//      分量数 > 1 ⇒ union，否则求补图分量 ⇒ join（cograph 保证二者至少一个 > 1）
//   ③ 递归下去；剥出来的点按「同样的类型合并成一簇」建成外层的 union/join 链
// 复杂度：剥点总代价 O(sum deg)（每条边只在端点被剥时看一次）+ 每层 O(|S| * n/64) 的
// 度数初始化；链族在最外层一次剥光 ⇒ 建树 O(n^2/64) 级别的初始化 + O(m)。
// 实测 pchain(n=8000): 3.31s -> 0.24s；chain: 0.09s -> 0.09s。
//
// 存储：对称 bitset 邻接矩阵（n * ceil(n/64) 个 u64），用 SWAR 64x64 块转置从
// 上三角输入一次性对称化（避免 n^2/2 次散写）。n=8000 ⇒ 8 MB。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static const int MOD = 998244353;

static int n, nw;                 // nw = ceil(n/64)
static vector<u64> ADJ;           // 对称邻接矩阵：ADJ[u*nw + w]，位 b = 边 (u, w*64+b)
static inline u64* rowOf(int u) { return ADJ.data() + (size_t)u * nw; }

// ---------------- 节点池（type: 0=叶子 1=union 2=join） ----------------
static vector<int> NDS_TYPE;
static vector<int> NDS_LEAF;       // 叶子节点存顶点号；非叶子为 -1
static vector<vector<int> > NDS_CH;
static inline int newNode(int type) {
    NDS_TYPE.push_back(type);
    NDS_LEAF.push_back(-1);
    NDS_CH.push_back(vector<int>());
    return (int)NDS_TYPE.size() - 1;
}
static inline int newLeaf(int v) {
    int id = newNode(0);
    NDS_LEAF[id] = v;
    return id;
}

// ---------------- 64x64 位矩阵转置（SWAR，Hacker's Delight） ----------------
static void transpose64(u64* a) {
    u64 m = 0x00000000FFFFFFFFULL;
    for (int j = 32; j > 0; j >>= 1, m ^= (m << j)) {
        for (int k = 0; k < 64; k = (k + j + 1) & ~j) {
            u64 t = ((a[k] >> j) ^ a[k + j]) & m;   // 交换 (k, 高位 j..2j-1) 与 (k+j, 低位 0..j-1)
            a[k] ^= (t << j);
            a[k + j] ^= t;
        }
    }
}

// 上三角 -> 对称（按 64x64 块转置后 OR 回去）. 调用前 ADJ 只含 j>i 的位.
static void symmetrize() {
    int nb = (n + 63) >> 6;
    vector<u64> blk(64);
    for (int bi = 0; bi < nb; bi++) {
        int base = bi * 64;
        int nrows = n - base; if (nrows > 64) nrows = 64;
        for (int bj = bi; bj < nb; bj++) {
            for (int t = 0; t < 64; t++) blk[t] = (t < nrows) ? rowOf(base + t)[bj] : 0;
            transpose64(blk.data());
            int jbase = bj * 64;
            for (int t = 0; t < 64; t++) {
                int j = jbase + t;
                if (j >= n) break;
                if (blk[t]) rowOf(j)[bi] |= blk[t];
            }
        }
    }
}

/* ---------------- 分解用的工作区 ---------------- */
static vector<int> DEG;            // 当前点集内的度
static vector<char> ALIVE;         // 当前点集内是否还在
static vector<int> CIDX;           // 分量编号
static vector<u64> MSK, VIS, FRN, NXT;

// 求 T 的连通分量（useComp=true 求补图分量）；返回分量数，分量编号写进 CIDX
static int findComps(const vector<int>& T, bool useComp) {
    int k = (int)T.size();
    int lo = T[0] >> 6, hi = lo;
    for (int i = 0; i < k; i++) { int w = T[i] >> 6; if (w < lo) lo = w; if (w > hi) hi = w; }
    int wc = hi - lo + 1;
    memset(VIS.data() + lo, 0, (size_t)wc * 8);
    int ncomp = 0;
    for (int ii = 0; ii < k; ii++) {
        int s0 = T[ii];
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
                    int b = __builtin_ctzll(f); f &= f - 1;
                    const u64* a = rowOf((wi << 6) + b);
                    if (useComp) { for (int j = lo; j <= hi; j++) NXT[j] |= ~a[j] & MSK[j]; }
                    else { for (int j = lo; j <= hi; j++) NXT[j] |= a[j] & MSK[j]; }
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

struct Task { vector<int> V; int parent; int slot; };

int main() {
    /* ---------------- 一次性读入 ---------------- */
    size_t cap = (size_t)1 << 24, len = 0;
    char* buf = (char*)malloc(cap);
    if (!buf) { fprintf(stderr, "OOM: input buffer\n"); abort(); }
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            char* nb = (char*)realloc(buf, cap);
            if (!nb) { fprintf(stderr, "OOM: input buffer grow\n"); abort(); }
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
    nw = (n + 63) >> 6;
    if ((double)n * (double)nw * 8.0 > 8.0e8) {   // 邻接矩阵 > 800MB：不静默截断，直接报错退出
        fprintf(stderr, "n=%d too large for this implementation (adj matrix %.0f MB)\n", n, (double)n * nw * 8.0 / 1048576.0);
        abort();
    }
    ADJ.assign((size_t)n * nw, 0);

    for (int i = 0; i < n - 1; i++) {
        u64* ri = rowOf(i);
        int base = i + 1;
        int L = (n - 1 - i + 3) >> 2;              // 本行 nibble 数 = ceil((n-1-i)/4)
        for (int c = 0; c < L; c++, base += 4) {
            int ch;
            do { ch = (p < len) ? (unsigned char)buf[p++] : '0'; }
            while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == 0);
            unsigned v = (ch <= '9') ? (unsigned)(ch - '0') : (unsigned)((ch | 32) - 'a' + 10);
            int cnt = n - base; if (cnt > 4) cnt = 4;
            if (cnt <= 0) break;
            v &= (cnt == 4) ? 15u : ((1u << cnt) - 1u);   // 题面保证未定义位为 0；仍夹一次，防脏位
            if (!v) continue;
            int wd = base >> 6, sh = base & 63;
            ri[wd] |= (u64)v << sh;
            if (sh + cnt > 64) ri[wd + 1] |= (u64)v >> (64 - sh);
        }
    }
    symmetrize();

    /* ---------------- 建 cotree：剥极值点 + 分量分解 ---------------- */
    DEG.assign(n, 0);
    ALIVE.assign(n, 0);
    CIDX.assign(n, 0);
    MSK.assign(nw, 0); VIS.assign(nw, 0); FRN.assign(nw, 0); NXT.assign(nw, 0);
    NDS_TYPE.reserve((size_t)3 * n + 8);
    NDS_LEAF.reserve((size_t)3 * n + 8);
    NDS_CH.reserve((size_t)3 * n + 8);

    int rootId = -1;
    {
        vector<Task> stk;
        {
            Task t;
            t.V.resize(n);
            for (int i = 0; i < n; i++) t.V[i] = i;
            t.parent = -1; t.slot = -1;
            stk.push_back(std::move(t));
        }
        vector<pair<int, int> > peels;
        vector<int> rem;
        while (!stk.empty()) {
            Task t = std::move(stk.back());
            stk.pop_back();
            vector<int>& V = t.V;
            int k = (int)V.size();
            int id;
            if (k == 1) {
                id = newLeaf(V[0]);
            } else {
                /* --- 当前点集的 mask 与度 --- */
                fill(MSK.begin(), MSK.end(), 0);
                int lo = V[0] >> 6, hi = lo;
                for (int i = 0; i < k; i++) {
                    int u = V[i];
                    MSK[u >> 6] |= 1ULL << (u & 63);
                    ALIVE[u] = 1;
                    int w = u >> 6; if (w < lo) lo = w; if (w > hi) hi = w;
                }
                for (int i = 0; i < k; i++) {
                    int u = V[i];
                    const u64* r = rowOf(u);
                    int d = 0;
                    for (int w = lo; w <= hi; w++) d += __builtin_popcountll(r[w] & MSK[w]);
                    DEG[u] = d;
                }
                /* --- 剥孤立 / 全连点 --- */
                peels.clear();
                int cnt = k;
                while (cnt >= 2) {
                    int found = -1, ty = 0;
                    for (int i = 0; i < k; i++) {
                        int u = V[i];
                        if (!ALIVE[u]) continue;
                        if (DEG[u] == 0) { found = u; ty = 1; break; }
                        if (DEG[u] == cnt - 1) { found = u; ty = 2; break; }
                    }
                    if (found < 0) break;
                    ALIVE[found] = 0;
                    cnt--;
                    MSK[found >> 6] &= ~(1ULL << (found & 63));
                    peels.push_back(make_pair(found, ty));
                    const u64* r = rowOf(found);
                    for (int w = lo; w <= hi; w++) {
                        u64 f = r[w] & MSK[w];
                        while (f) { int b = __builtin_ctzll(f); f &= f - 1; DEG[(w << 6) + b]--; }
                    }
                }
                /* --- 剩下的点集再分解 --- */
                int inner = -1;
                if (cnt == 1) {
                    for (int i = 0; i < k; i++) if (ALIVE[V[i]]) { inner = newLeaf(V[i]); break; }
                } else {
                    rem.clear();
                    for (int i = 0; i < k; i++) if (ALIVE[V[i]]) rem.push_back(V[i]);
                    int nc = findComps(rem, false);
                    int ty2 = 1;
                    if (nc == 1) {
                        nc = findComps(rem, true);
                        ty2 = 2;
                        if (nc == 1) {   // cograph 的诱导子图仍是 cograph ⇒ 只有非法输入才会到这里
                            fprintf(stderr, "not a cograph: |S|=%d has neither isolated/universal vertex nor a split\n", (int)rem.size());
                            abort();
                        }
                    }
                    inner = newNode(ty2);
                    NDS_CH[inner].assign(nc, -1);
                    vector<int> cpos(nc + 1, 0), compsFlat(rem.size());
                    for (size_t i = 0; i < rem.size(); i++) cpos[CIDX[rem[i]] + 1]++;
                    for (int i = 0; i < nc; i++) cpos[i + 1] += cpos[i];
                    {
                        vector<int> cur(cpos.begin(), cpos.end() - 1);
                        for (size_t i = 0; i < rem.size(); i++) compsFlat[cur[CIDX[rem[i]]]++] = rem[i];
                    }
                    for (int i = 0; i < nc; i++) {
                        Task ct;
                        ct.V.assign(compsFlat.begin() + cpos[i], compsFlat.begin() + cpos[i + 1]);
                        ct.parent = inner; ct.slot = i;
                        stk.push_back(std::move(ct));
                    }
                }
                /* --- 把剥出来的点套在外层（同样的类型合并成一层） --- */
                int cur = inner;
                for (int i = (int)peels.size() - 1; i >= 0; ) {
                    int ty = peels[i].second;
                    int j = i;
                    while (j > 0 && peels[j - 1].second == ty) j--;
                    int gid = newNode(ty);
                    vector<int>& gc = NDS_CH[gid];
                    if (ty == 2) {
                        // join：大块先乘，后续全是 (1+x) 快路径 ⇒ 链族每层 O(n) 而不是 O(n^2)
                        // 注意：cur 可能是「分量节点」，它的孩子槽位还有待处理任务在填 ——
                        // 绝不能把它的 ch 移走/复制（会拿到 -1 或空）。这里只挂引用、不合并。
                        if (cur >= 0) gc.push_back(cur);
                        for (int t2 = j; t2 <= i; t2++) gc.push_back(newLeaf(peels[t2].first));
                    } else {
                        for (int t2 = j; t2 <= i; t2++) gc.push_back(newLeaf(peels[t2].first));
                        if (cur >= 0) gc.push_back(cur);
                    }
                    cur = gid;
                    i = j - 1;
                }
                id = cur;
            }
            if (t.parent < 0) rootId = id;
            else NDS_CH[t.parent][t.slot] = id;
        }
    }

    /* ---------------- DP（先序再逆序 ⇒ 孩子恒先于父亲算完） ---------------- */
    int m = (int)NDS_TYPE.size();
    vector<int> order;
    order.reserve(m);
    {
        vector<int> st;
        st.push_back(rootId);
        while (!st.empty()) {
            int x = st.back(); st.pop_back();
            order.push_back(x);
            const vector<int>& c = NDS_CH[x];
            for (size_t i = 0; i < c.size(); i++) st.push_back(c[i]);
        }
    }
    vector<vector<int> > pol(m);
    for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
        int id = order[oi];
        if (NDS_TYPE[id] == 0) { pol[id].assign(2, 1); continue; }
        const vector<int>& ch = NDS_CH[id];
        if (NDS_TYPE[id] == 1) {           // union: F = 1 + sum(F_c - 1)
            int dmax = 0;
            for (size_t i = 0; i < ch.size(); i++) { int s = (int)pol[ch[i]].size() - 1; if (s > dmax) dmax = s; }
            vector<int>& F = pol[id];
            F.assign(dmax + 1, 0);
            F[0] = 1;
            for (size_t i = 0; i < ch.size(); i++) {
                int c = ch[i];
                const vector<int>& G = pol[c];
                int gn = (int)G.size();
                for (int j = 1; j < gn; j++) { int x = F[j] + G[j]; F[j] = (x >= MOD) ? (x - MOD) : x; }
                vector<int>().swap(pol[c]);
            }
        } else {                            // join: F = prod(F_c)
            vector<int> F(1, 1);
            for (size_t i = 0; i < ch.size(); i++) {
                int c = ch[i];
                const vector<int>& G = pol[c];
                int dm = (int)G.size() - 1;
                if (dm <= 0) { vector<int>().swap(pol[c]); continue; }
                if (dm == 1 && G[1] == 1) {  // 乘 (1+x) 的快路径
                    F.push_back(0);
                    for (int t = (int)F.size() - 1; t >= 1; t--) { int x = F[t] + F[t - 1]; F[t] = (x >= MOD) ? (x - MOD) : x; }
                    vector<int>().swap(pol[c]);
                    continue;
                }
                int dn = (int)F.size() - 1;
                vector<int> R(dn + dm + 1, 0);
                for (int s = 0; s <= dn + dm; s++) {
                    int l = s - dm; if (l < 0) l = 0;
                    int h = s; if (h > dn) h = dn;
                    u64 acc = 0; int tick = 0;
                    for (int a = l; a <= h; a++) {
                        acc += (u64)F[a] * (u64)G[s - a];
                        if (++tick == 16) { acc %= MOD; tick = 0; }   // 16*(MOD-1)^2 < 2^64
                    }
                    R[s] = (int)(acc % MOD);
                }
                F.swap(R);
                vector<int>().swap(pol[c]);
            }
            pol[id].swap(F);
        }
    }

    /* ---------------- 输出 ---------------- */
    {
        const vector<int>& F = pol[rootId];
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
