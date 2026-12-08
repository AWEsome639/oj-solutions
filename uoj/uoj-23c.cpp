// UOJ #23 【UR #1】跳蚤国王下江南 —— 第 3 次（C 版：重链分治 + NTT）
// 模型与 uoj-23.cpp / uoj-23b.cpp 完全一致（同一 block-cut 树、同一环公式、同一 heavy 选法）：
//   P_x = base_x + m_x * P_heavy(x)，其中
//     vertex 块:  m = 1 (heavy 是环孩子, 偏移 0) 或 x (heavy 是桥孩子)
//                 base = 1 + Σ_light桥 x·P_c + Σ_light环 P_c
//     cycle 块:   m = x^hi + x^(k-hi)   (hi = heavy 孩子在环上的位置)
//                 base = Σ_light (x^i + x^(k-i))·P_c
//   沿重链展开: P_top = Σ_i (m_1...m_{i-1})·base_i  —— 用分治求 (Prod, Sum)：
//     Prod[l,r] = Prod[l,mid]*Prod[mid+1,r]
//     Sum[l,r]  = Sum[l,mid] + Prod[l,mid]*Sum[mid+1,r]
//   只保留次数 <= H[chainTop] 的系数（精确：所有因子非负次幂、只加/乘，低次不受高次影响）。
// 复杂度：O(n log^2 n)；答案语义一字未改。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <utility>
using namespace std;
static const int MOD = 998244353;
static inline int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }

/* ---------------- NTT ---------------- */
static int modpow(long long b, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return (int)r;
}
static void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = modpow(3, (MOD - 1) / len);
        if (inv) w = modpow(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long cur = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(cur * a[i + j + half] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + half] = y;
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int ninv = modpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (long long)a[i] * ninv % MOD;
    }
}
// 截断乘法：返回 A*B 的系数（index=次数）截到 lim；先剥前后零减少卷积规模，结果按偏移放回
static vector<int> mulTrunc(const vector<int> &A, const vector<int> &B, int lim) {
    vector<int> R;
    if (lim <= 0) return R;
    int la = 0, ra = (int)A.size();
    while (la < ra && A[la] == 0) la++;
    while (ra > la && A[ra - 1] == 0) ra--;
    int lb = 0, rb = (int)B.size();
    while (lb < rb && B[lb] == 0) lb++;
    while (rb > lb && B[rb - 1] == 0) rb--;
    if (la == ra || lb == rb) return R;
    int off = la + lb;
    if (off >= lim) return R;
    int as = ra - la, bs = rb - lb;
    int need = as + bs - 1;
    int outlen = need < lim - off ? need : lim - off;
    R.assign(off + outlen, 0);
    if (as == 1) {
        long long c = A[la];
        if (!c) return R;
        for (int i = 0; i < outlen; i++) R[off + i] = (int)(c * B[lb + i] % MOD);
        return R;
    }
    if (bs == 1) {
        long long c = B[lb];
        if (!c) return R;
        for (int i = 0; i < outlen; i++) R[off + i] = (int)(c * A[la + i] % MOD);
        return R;
    }
    if ((long long)as * bs <= 2048) {
        for (int i = 0; i < as; i++) {
            int ai = A[la + i];
            if (!ai) continue;
            int jmax = bs;
            if (i + jmax > outlen) jmax = outlen - i;
            for (int j = 0; j < jmax; j++) {
                long long v = (long long)ai * B[lb + j];
                R[off + i + j] = (int)((R[off + i + j] + v) % MOD);
            }
        }
        return R;
    }
    int sz = 1;
    while (sz < need) sz <<= 1;
    vector<int> X(sz, 0), Y(sz, 0);
    for (int i = 0; i < as; i++) X[i] = A[la + i];
    for (int i = 0; i < bs; i++) Y[i] = B[lb + i];
    ntt(X, false); ntt(Y, false);
    for (int i = 0; i < sz; i++) X[i] = (long long)X[i] * Y[i] % MOD;
    ntt(X, true);
    for (int i = 0; i < outlen; i++) R[off + i] = X[i];
    return R;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> eu(m), ev(m);
    vector<vector<pair<int,int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; scanf("%d %d", &a, &b);
        eu[i] = a; ev[i] = b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    /* ---- iterative DFS: dfn, parent, depth, back edges ---- */
    vector<int> par(n + 1, 0), parE(n + 1, -1), dep(n + 1, 0), dfn(n + 1, 0), itr(n + 1, 0);
    vector<pair<int,int>> backE; // (descendant, ancestor)
    vector<int> stk; stk.reserve(n);
    int dfnc = 0;
    dfn[1] = ++dfnc; stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        if (itr[u] < (int)adj[u].size()) {
            pair<int,int> pr = adj[u][itr[u]++];
            int w = pr.first, eid = pr.second;
            if (eid == parE[u]) continue;
            if (dfn[w]) { if (dfn[w] < dfn[u]) backE.push_back({u, w}); continue; }
            par[w] = u; parE[w] = eid; dep[w] = dep[u] + 1; dfn[w] = ++dfnc; stk.push_back(w);
        } else { stk.pop_back(); }
    }
    /* ---- extract cycles from back edges (edge-disjoint in a cactus) ---- */
    int nc = 0;
    vector<int> cycK, cycTop;
    vector<vector<pair<int,int>>> cycCh;   // (vertex, shift i from top)
    vector<int> pnode(n + 1, 0), shiftv(n + 1, 0);
    vector<int> edgeCyc(m, -1);
    for (auto &be : backE) {
        int u = be.first, anc = be.second;
        vector<int> pathv; int x = u;
        while (x != anc) { pathv.push_back(x); x = par[x]; }
        reverse(pathv.begin(), pathv.end());          // top -> bottom
        int k = (int)pathv.size() + 1;
        int cid = nc++;
        cycK.push_back(k); cycTop.push_back(anc);
        vector<pair<int,int>> chs;
        for (int j = 0; j < (int)pathv.size(); j++) {
            int v = pathv[j], i = j + 1;
            pnode[v] = n + 1 + cid; shiftv[v] = i;
            edgeCyc[parE[v]] = cid;
            chs.push_back({v, i});
        }
        cycCh.push_back(chs);
    }
    int V = n + nc;
    vector<vector<int>> ch(V + 1);
    for (int v = 2; v <= n; v++) {
        if (!pnode[v]) { pnode[v] = par[v]; shiftv[v] = 1; }   // bridge
        ch[pnode[v]].push_back(v);
    }
    for (int c = 0; c < nc; c++) ch[cycTop[c]].push_back(n + 1 + c);
    /* ---- BFS order (parents first) ---- */
    vector<int> ord; ord.reserve(V); ord.push_back(1);
    for (int i = 0; i < (int)ord.size(); i++) { int x = ord[i]; for (int c : ch[x]) ord.push_back(c); }
    /* ---- heights ---- */
    vector<int> H(V + 1, 0);
    for (int idx = (int)ord.size() - 1; idx >= 0; --idx) {
        int x = ord[idx], h = 0;
        if (x <= n) { for (int c : ch[x]) { int cand = (c <= n ? 1 + H[c] : H[c]); if (cand > h) h = cand; } }
        else { int C = x - n - 1, k = cycK[C];
               for (auto &pr : cycCh[C]) { int cand = max(pr.second, k - pr.second) + H[pr.first]; if (cand > h) h = cand; } }
        H[x] = h;
    }
    if (n <= 1) return 0;
    /* ---- heavy child (same criterion as A/B: strictly greater wins, first max) ---- */
    vector<int> heavy(V + 1, 0), pb(V + 1, 0);
    for (int idx = 0; idx < (int)ord.size(); ++idx) {
        int x = ord[idx];
        for (int c : ch[x]) pb[c] = x;
        if (x <= n) {
            int best = 0, bc = -1;
            for (int c : ch[x]) { int cand = (c <= n ? 1 + H[c] : H[c]); if (cand > bc) { bc = cand; best = c; } }
            heavy[x] = best;
        } else {
            int C = x - n - 1, k = cycK[C], best = 0, bc = -1;
            for (auto &pr : cycCh[C]) { int cand = max(pr.second, k - pr.second) + H[pr.first];
                                        if (cand > bc) { bc = cand; best = pr.first; } }
            heavy[x] = best;
        }
    }
    /* ---- chain tops (root or light child), processed bottom-up ---- */
    vector<int> topo;
    for (int x : ord) if (!pb[x] || heavy[pb[x]] != x) topo.push_back(x);
    vector<long long> ao(V + 1, 0);
    vector<int> al(V + 1, 0);
    long long arenaCap = 0;
    for (int t : topo) arenaCap += (long long)H[t] + 1;
    vector<int> arena; arena.reserve((size_t)arenaCap);
    vector<int> ans;
    vector<int> chain; chain.reserve(64);
    vector<vector<int>> mpol, bpol;
    for (int ti = (int)topo.size() - 1; ti >= 0; ti--) {
        int t = topo[ti];
        chain.clear();
        chain.push_back(t);
        while (heavy[chain.back()]) chain.push_back(heavy[chain.back()]);
        int clen = (int)chain.size();
        int lim = H[t] + 1;
        mpol.assign(clen, vector<int>());
        bpol.assign(clen, vector<int>());
        for (int q = 0; q < clen; q++) {
            int x = chain[q];
            /* ---- transfer m_x ---- */
            if (x <= n) {
                int hc = heavy[x];
                if (hc && hc <= n) { mpol[q].assign(2, 0); mpol[q][1] = 1; }   // bridge heavy: x^1
                else { mpol[q].assign(1, 1); }                                 // cycle heavy or none: 1
            } else {
                int C = x - n - 1, k = cycK[C];
                int hi = shiftv[heavy[x]], lo = k - hi;
                int d1 = hi < lo ? hi : lo, d2 = hi < lo ? lo : hi;
                mpol[q].assign(d2 + 1, 0);
                mpol[q][d1] = addmod(mpol[q][d1], 1);
                mpol[q][d2] = addmod(mpol[q][d2], 1);
            }
            /* ---- base b_x ---- */
            vector<int> &bs = bpol[q];
            int need = (x <= n) ? 1 : 0;
            for (int c : ch[x]) {
                if (c == heavy[x]) continue;
                int len1, len2 = -1;
                if (x <= n) { len1 = (c <= n ? 1 : 0) + al[c]; }
                else { int C = x - n - 1, k = cycK[C], i = shiftv[c];
                       len1 = i + al[c]; len2 = (k - i) + al[c]; }
                if (len1 > need) need = len1;
                if (len2 > need) need = len2;
            }
            bs.assign(need, 0);
            if (x <= n) bs[0] = 1;
            for (int c : ch[x]) {
                if (c == heavy[x]) continue;
                const int *src = arena.data() + ao[c];
                int cl = al[c];
                if (x <= n) {
                    int off = (c <= n ? 1 : 0);
                    for (int j = 0; j < cl; j++) bs[off + j] = addmod(bs[off + j], src[j]);
                } else {
                    int C = x - n - 1, k = cycK[C], i = shiftv[c];
                    int o2 = k - i;
                    for (int j = 0; j < cl; j++) {
                        bs[i + j] = addmod(bs[i + j], src[j]);
                        bs[o2 + j] = addmod(bs[o2 + j], src[j]);
                    }
                }
            }
            if ((int)bs.size() > lim) { fprintf(stderr, "FATAL base overflow\n"); abort(); }
        }
        /* ---- divide & conquer on the chain ---- */
        struct Res { vector<int> prod, sum; };
        function<Res(int,int)> dc = [&](int l, int r) -> Res {
            if (l == r) { Res z; z.prod.swap(mpol[l]); z.sum.swap(bpol[l]); return z; }
            int mid = (l + r) >> 1;
            Res A = dc(l, mid), B = dc(mid + 1, r);
            Res z;
            z.prod = mulTrunc(A.prod, B.prod, lim);
            vector<int> t = mulTrunc(A.prod, B.sum, lim);
            size_t sz = A.sum.size() > t.size() ? A.sum.size() : t.size();
            z.sum.assign(sz, 0);
            for (size_t i = 0; i < A.sum.size(); i++) z.sum[i] = A.sum[i];
            for (size_t i = 0; i < t.size(); i++) z.sum[i] = addmod(z.sum[i], t[i]);
            return z;
        };
        Res res = dc(0, clen - 1);
        if ((int)res.sum.size() > lim) { fprintf(stderr, "FATAL sum overflow\n"); abort(); }
        ao[t] = (long long)arena.size();
        al[t] = (int)res.sum.size();
        arena.insert(arena.end(), res.sum.begin(), res.sum.end());
        if (t == 1) ans.swap(res.sum);
    }
    /* ---- output ---- */
    {
        string out; out.reserve((size_t)n * 4);
        char buf[16];
        for (int l = 1; l <= n - 1; l++) {
            int val = (l < (int)ans.size()) ? ans[l] : 0;
            int len = snprintf(buf, sizeof(buf), "%d\n", val);
            out.append(buf, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
