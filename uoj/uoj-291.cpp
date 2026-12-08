// UOJ #291 【ZJOI2017】树状数组
//
// 模型（由官方样例反推 + 逐操作线性化验证）：
//   可怜的错误树状数组把 Add 的方向写成向下(x-=lowbit)、Find 写成向上(x+=lowbit)，
//   于是 Find(x) 恰好等于 xor_{i=x..n} A_i（suffix xor），Find(0)=0。
//   程序答案 = Find(r) xor Find(l-1)，正确 = xor_{i=l..r} A_i。
//   两者不同的位置集合 D：
//     l >= 2 : D = {l-1, r}
//     l == 1 : D = [1,r-1] ∪ [r+1,n]   （= 全集去掉 r）
//
// 概率：每次操作在 [l_u,r_u] 里等概率取一个 x 翻转 A_x。对位置集合 D，令
//   E = E[(-1)^{xor_{i∈D} A_i}] = ∏_u ( 1 - 2*|D∩[l_u,r_u]| / len_u )
// 则 P(xor_{i∈D} A_i = 0) = (1+E)/2。注意不同位置的 A_i **不独立**（同一次操作
// 只能命中一个位置），因此不能把各点边缘概率直接相乘 —— 官方样例这一项就能分辨。
//
// 于是
//   l == 1 : E = (-1)^{op_cnt} * ∏_{u∋r} c_u
//   l >= 2 : E = (∏_{u∋p} c_u)(∏_{u∋q} c_u) / (∏_{u∋p,u∋q} c_u)^2 * ∏_{u∋p,u∋q} e_u
//            其中 p=l-1, q=r, c_u=(len-2)/len, e_u=(len-4)/len
// 用"零点计数 + 非零乘积"的 z-product 表示以避免除零；2D 支配积用
// 外层 Fenwick(l) + 内层 Fenwick(反向 r) 实现，离线压缩，O(log^2 n)/操作。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

static const int MOD = 998244353;
static const int INV2 = (MOD + 1) / 2;

static inline int madd(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
static inline int msub(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mmul(long long a, long long b) { return (int)((a * b) % MOD); }

static int mpow(int a, int e) {
    long long r = 1, b = a;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return (int)r;
}

// ---------- 2D 支配积：prod over { l_u <= p, r_u >= q } ----------
// 外层 Fenwick 下标 = l；内层 Fenwick 下标 = (n+1-r) 的前缀。
// 每个格子存 (非零因子乘积, 零因子个数)，两个权重 c / e 各一套。

struct Node2D {
    std::vector<int> pos;   // 该外层节点里出现过的 rr = n+1-r，升序去重
    std::vector<int> prodC, zC;
    std::vector<int> prodE, zE;
};

static int N, M;
static std::vector<Node2D> outer;   // 1..N

// 离线：把每个修改操作挂到外层 Fenwick 的 O(log N) 个节点里，收集 rr
static void build(const std::vector<int>& opL, const std::vector<int>& opR,
                  const std::vector<char>& isUpd, const std::vector<int>& updIdx) {
    outer.assign(N + 1, Node2D());
    for (size_t k = 0; k < updIdx.size(); k++) {
        int u = updIdx[k];
        for (int i = opL[u]; i <= N; i += i & (-i))
            outer[i].pos.push_back(N + 1 - opR[u]);
    }
    for (int i = 1; i <= N; i++) {
        std::vector<int>& v = outer[i].pos;
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        size_t sz = v.size();
        outer[i].prodC.assign(sz + 1, 1); outer[i].zC.assign(sz + 1, 0);
        outer[i].prodE.assign(sz + 1, 1); outer[i].zE.assign(sz + 1, 0);
    }
    (void)isUpd;
}

static inline void insert(int l, int r, int c, int zc, int e, int ze) {
    int rr = N + 1 - r;
    for (int i = l; i <= N; i += i & (-i)) {
        Node2D& nd = outer[i];
        int p = (int)(std::lower_bound(nd.pos.begin(), nd.pos.end(), rr) - nd.pos.begin()) + 1;
        int sz = (int)nd.pos.size();
        if (p > sz) { printf("FATAL: inner index out of range\n"); abort(); }
        for (int j = p; j <= sz; j += j & (-j)) {
            if (zc) nd.zC[j] += 1; else nd.prodC[j] = mmul(nd.prodC[j], c);
            if (ze) nd.zE[j] += 1; else nd.prodE[j] = mmul(nd.prodE[j], e);
        }
    }
}

// 返回 (非零乘积, 零个数) over { l <= p, r >= q }
static inline void query2D(int p, int q, int& prodC, int& zC, int& prodE, int& zE) {
    prodC = 1; zC = 0; prodE = 1; zE = 0;
    if (p <= 0 || q > N) return;
    int lim = N + 1 - q;                    // rr <= lim  <=>  r >= q
    for (int i = p; i > 0; i -= i & (-i)) {
        Node2D& nd = outer[i];
        int k = (int)(std::upper_bound(nd.pos.begin(), nd.pos.end(), lim) - nd.pos.begin());
        for (int j = k; j > 0; j -= j & (-j)) {
            prodC = mmul(prodC, nd.prodC[j]); zC += nd.zC[j];
            prodE = mmul(prodE, nd.prodE[j]); zE += nd.zE[j];
        }
    }
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) { printf("FATAL: bad header\n"); abort(); }
    if (N < 1 || N > 100000 || M < 0 || M > 100000) { printf("FATAL: n/m out of range\n"); abort(); }

    std::vector<int> opT(M), opL(M), opR(M);
    std::vector<int> updIdx;
    for (int i = 0; i < M; i++) {
        if (scanf("%d %d %d", &opT[i], &opL[i], &opR[i]) != 3) { printf("FATAL: bad op\n"); abort(); }
        if (opL[i] < 1 || opR[i] > N || opL[i] > opR[i]) { printf("FATAL: bad range\n"); abort(); }
        if (opT[i] == 1) updIdx.push_back(i);
    }
    std::vector<char> isUpd(M, 0);
    for (size_t k = 0; k < updIdx.size(); k++) isUpd[updIdx[k]] = 1;

    build(opL, opR, isUpd, updIdx);

    long long opCnt = 0;
    for (int i = 0; i < M; i++) {
        int l = opL[i], r = opR[i];
        if (opT[i] == 1) {
            long long len = r - l + 1;
            int invLen = mpow((int)(len % MOD), MOD - 2);
            int c = mmul(msub((int)(len % MOD), 2), invLen);   // (len-2)/len
            int e = mmul(msub((int)(len % MOD), 4), invLen);   // (len-4)/len
            insert(l, r, c, (len == 2), e, (len == 4));
            opCnt++;
        } else {
            int E;
            if (l == 1) {
                // E = (-1)^opCnt * prod_{u 覆盖 r} c_u  = P(r, r)
                int pc, zc, pe, ze;
                query2D(r, r, pc, zc, pe, ze);
                (void)pe; (void)ze;
                int val = (zc > 0) ? 0 : pc;
                E = (opCnt & 1) ? msub(0, val) : val;
            } else {
                int p = l - 1, q = r;
                int p1, z1, pe1, ze1;
                int p2, z2, pe2, ze2;
                int p3, z3, pe3, ze3;
                query2D(p, p, p1, z1, pe1, ze1);   // 覆盖 p 的全部
                query2D(q, q, p2, z2, pe2, ze2);   // 覆盖 q 的全部
                query2D(p, q, p3, z3, pe3, ze3);   // 同时覆盖 p,q
                int zeros = (z1 - z3) + (z2 - z3) + ze3;
                if (zeros < 0) { printf("FATAL: negative zero count\n"); abort(); }
                if (zeros > 0) {
                    E = 0;
                } else {
                    // (p1/p3) * (p2/p3) * pe3
                    int inv3 = mpow(p3, MOD - 2);
                    E = mmul(mmul(p1, p2), mmul(mmul(inv3, inv3), pe3));
                }
            }
            int ans = mmul(madd(1, E), INV2);
            printf("%d\n", ans);
        }
    }
    return 0;
}
