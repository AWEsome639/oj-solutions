// UOJ #632 挑战最大团
#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <climits>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <utility>
#include <iostream>
#include <limits>
// 题意：给定 n 点"优美"图（= 无诱导 P4 = cograph），对每个 i 求大小为 i 的团个数 mod 998244353。
// 做法：建 cotree（连通分量 / 补图连通分量递归分裂），做 O(n^2) 的生成函数 DP。
//   leaf {v}:  F = 1 + x
//   union  :  F = 1 + sum(F_c - 1)      （无跨边，团只能落在一个分量内）
//   join   :  F = prod(F_c)             （跨边全有，团 = 各分量团的笛卡尔并）
// 生成函数系数即答案。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static const int MOD = 998244353;

static int n, W;
static vector<u64> ADJ;  // n * W 邻接矩阵（位）
static inline u64* row(int u) { return ADJ.data() + (size_t)u * W; }

/* ---------------- 快速输入 ---------------- */
static vector<char> INBUF;
static size_t IPOS = 0, ILEN = 0;
static inline int gc() {
    if (IPOS == ILEN) return -1;
    return (unsigned char)INBUF[IPOS++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline int hexVal(int c) { return (c <= '9') ? (c - '0') : ((c | 32) - 'a' + 10); }

/* ---------------- 分裂用 scratch ---------------- */
static vector<u64> vis_, fr_, nx_, mask_;
static vector<int> compIdx_;

// 在 V 上求 (补)图连通分量；useComp=true 表示走补图。
// 返回分量个数，分量编号写入 compIdx_。
static int findComps(const int* V, int k, bool useComp, int lo, int hi) {
    int wc = hi - lo + 1;
    memset(vis_.data() + lo, 0, (size_t)wc * 8);
    u64* M = mask_.data();
    int ncomp = 0;
    for (int ii = 0; ii < k; ii++) {
        int s = V[ii];
        if ((vis_[s >> 6] >> (s & 63)) & 1) continue;
        int ci = ncomp++;
        memset(fr_.data() + lo, 0, (size_t)wc * 8);
        fr_[s >> 6] |= 1ULL << (s & 63);
        vis_[s >> 6] |= 1ULL << (s & 63);
        compIdx_[s] = ci;
        for (;;) {
            bool any = false;
            memset(nx_.data() + lo, 0, (size_t)wc * 8);
            for (int wi = lo; wi <= hi; wi++) {
                u64 f = fr_[wi];
                while (f) {
                    int b = __builtin_ctzll(f);
                    f &= f - 1;
                    const u64* a = row(wi * 64 + b);
                    if (useComp) {
                        for (int j = lo; j <= hi; j++) nx_[j] |= ~a[j] & M[j];
                    } else {
                        for (int j = lo; j <= hi; j++) nx_[j] |= a[j] & M[j];
                    }
                }
            }
            for (int j = lo; j <= hi; j++) {
                u64 x = nx_[j] & ~vis_[j];
                nx_[j] = x;
                if (x) {
                    any = true;
                    vis_[j] |= x;
                    u64 y = x;
                    while (y) {
                        int b = __builtin_ctzll(y);
                        y &= y - 1;
                        compIdx_[(j << 6) + b] = ci;
                    }
                }
            }
            if (!any) break;
            memcpy(fr_.data() + lo, nx_.data() + lo, (size_t)wc * 8);
        }
    }
    return ncomp;
}

/* ---------------- cotree ---------------- */
// 节点类型：0 = 叶子，1 = union（G 不连通），2 = join（补图不连通）
struct Node {
    int type;
    int fc, nc;          // children 区间
    vector<int> poly;
};
static vector<Node> nodes;
static vector<int> childs;

// 任务：顶点集合 + 已知信息（0 未知，1 已知 G 连通，2 已知补图连通）
struct Task {
    vector<int> V;
    int known;
    int id;
};

int main() {
    // 读入全部
    {
        FILE* f = stdin;
        INBUF.resize(1 << 20);
        ILEN = 0; IPOS = 0;
        // 直接一次性读入（n<=8000 时输入 <= ~16MB）
        size_t cap = 1 << 22, len = 0;
        INBUF.resize(cap);
        for (;;) {
            if (len + (1 << 20) > cap) { cap *= 2; INBUF.resize(cap); }
            size_t got = fread(INBUF.data() + len, 1, 1 << 20, f);
            len += got;
            if (got < (1 << 20)) break;
        }
        ILEN = len;
    }
    n = readInt();
    W = (n + 63) >> 6;
    ADJ.assign((size_t)n * W, 0);

    for (int i = 0; i < n - 1; i++) {
        int L = (n - 1 - i + 3) / 4;
        u64* ri = row(i);
        for (int c = 0; c < L; c++) {
            int ch = gc();
            while (ch != -1 && (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t')) ch = gc();
            if (ch == -1) ch = '0';  // 合法输入走不到；宁可补 0 也不静默不输出
            int v = hexVal(ch);
            int base = i + 1 + 4 * c;
            int cnt = min(4, n - base);
            if (cnt <= 0) continue;
            // 行 i：写 base..base+cnt-1 位
            int wd = base >> 6, sh = base & 63;
            if (sh + cnt <= 64) {
                ri[wd] |= (u64)v << sh;
            } else {
                ri[wd] |= (u64)v << sh;
                ri[wd + 1] |= (u64)v >> (64 - sh);
            }
            // 对称位
            for (int b = 0; b < cnt; b++) {
                if ((v >> b) & 1) {
                    int t = base + b;
                    row(t)[i >> 6] |= 1ULL << (i & 63);
                }
            }
        }
    }

    vis_.assign(W, 0); fr_.assign(W, 0); nx_.assign(W, 0); mask_.assign(W, 0);
    compIdx_.assign(n, 0);

    nodes.reserve(2 * n + 10);
    childs.reserve(2 * n + 10);

    {
        vector<int> all(n);
        for (int i = 0; i < n; i++) all[i] = i;
        nodes.push_back(Node{0, 0, 0, {}});
        vector<Task> stk;
        stk.push_back(Task{std::move(all), 0, 0});
        while (!stk.empty()) {
            Task t = std::move(stk.back());
            stk.pop_back();
            int id = t.id;
            int k = (int)t.V.size();
            if (k == 1) { nodes[id].type = 0; continue; }
            int lo = t.V[0] >> 6, hi = lo;
            for (int v : t.V) { int w = v >> 6; if (w < lo) lo = w; if (w > hi) hi = w; }
            {
                int wc = hi - lo + 1;
                memset(mask_.data() + lo, 0, (size_t)wc * 8);
                for (int v : t.V) mask_[(size_t)(v >> 6)] |= 1ULL << (v & 63);
            }
            int nc = 0;
            int type = -1;
            // known: 1 = G 连通(需查补图), 2 = 补连通(需查 G), 0 = 未知(先查 G)
            if (t.known != 1) {
                nc = findComps(t.V.data(), k, false, lo, hi);
                if (nc > 1) type = 1;
            }
            if (type == -1) {
                // 需要查补图
                nc = findComps(t.V.data(), k, true, lo, hi);
                if (nc > 1) type = 2;
            }
            if (type == -1) {
                // 两者都连通：合法 cograph 只有 |V|==1，这里 k>1 说明输入非法；兜底当叶子
                nodes[id].type = 0;
                continue;
            }
            nodes[id].type = type;
            int fc = (int)childs.size();
            nodes[id].fc = fc;
            nodes[id].nc = nc;
            // 按 compIdx 分桶
            vector<int> cnt(nc + 1, 0), pos(nc + 1, 0);
            for (int v : t.V) cnt[compIdx_[v]]++;
            for (int i = 1; i <= nc; i++) pos[i] = pos[i - 1] + cnt[i - 1];
            vector<int> flat(k);
            {
                vector<int> cur(nc);
                for (int i = 0; i < nc; i++) cur[i] = pos[i];
                for (int v : t.V) flat[cur[compIdx_[v]]++] = v;
            }
            int childKnown = (type == 1) ? 1 : 2;
            for (int i = 0; i < nc; i++) {
                int cid = (int)nodes.size();
                nodes.push_back(Node{0, 0, 0, {}});
                childs.push_back(cid);
                vector<int> sub(flat.begin() + pos[i], flat.begin() + pos[i + 1]);
                stk.push_back(Task{std::move(sub), childKnown, cid});
            }
        }
    }

    // 逆序 DP（孩子 id 一定大于父亲）
    int m = (int)nodes.size();
    for (int id = m - 1; id >= 0; id--) {
        Node& nd = nodes[id];
        if (nd.type == 0) { nd.poly.assign(2, 0); nd.poly[0] = 1; nd.poly[1] = 1; continue; }
        if (nd.type == 1) {
            // union: F = 1 + sum(F_c - 1)
            int deg = 0;
            for (int i = 0; i < nd.nc; i++) deg = max(deg, (int)nodes[childs[nd.fc + i]].poly.size() - 1);
            vector<int> F(deg + 1, 0);
            F[0] = 1;
            for (int i = 0; i < nd.nc; i++) {
                vector<int>& G = nodes[childs[nd.fc + i]].poly;
                for (int j = 1; j < (int)G.size(); j++) {
                    int x = F[j] + G[j];
                    F[j] = (x >= MOD) ? (x - MOD) : x;
                }
                G.clear(); G.shrink_to_fit();
            }
            nd.poly = std::move(F);
        } else {
            // join: F = prod F_c
            vector<int> F(1, 1);
            for (int i = 0; i < nd.nc; i++) {
                vector<int>& G = nodes[childs[nd.fc + i]].poly;
                int dn = (int)F.size() - 1, dm = (int)G.size() - 1;
                vector<int> R(dn + dm + 1, 0);
                for (int a = 0; a <= dn; a++) {
                    if (!F[a]) continue;
                    long long fa = F[a];
                    for (int b = 0; b <= dm; b++) {
                        if (!G[b]) continue;
                        R[a + b] = (int)((R[a + b] + fa * G[b]) % MOD);
                    }
                }
                F = std::move(R);
                G.clear(); G.shrink_to_fit();
            }
            nd.poly = std::move(F);
        }
    }

    // 输出 c_1..c_n
    {
        vector<int>& F = nodes[0].poly;
        string out;
        out.reserve((size_t)n * 10 + 16);
        char buf[16];
        for (int i = 1; i <= n; i++) {
            int val = (i < (int)F.size()) ? F[i] : 0;
            int len = 0;
            if (val == 0) buf[len++] = '0';
            else { while (val) { buf[len++] = char('0' + val % 10); val /= 10; } }
            while (len) out.push_back(buf[--len]);
            out.push_back(i == n ? '\n' : ' ');
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
