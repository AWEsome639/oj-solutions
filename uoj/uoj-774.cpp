// UOJ #774 【CSP-S 2022】策略游戏
// 形态：附件只有 game*.in/ans（无 *.h + grader.cpp）→ 标准 IO，含 main。
// 小 L 选 x 后，小 Q 必然选让 A_x*B_y 最小的 y：
//   A_x > 0 → y 取 B 区间最小值，得分 A_x*Bmin
//   A_x < 0 → y 取 B 区间最大值，得分 A_x*Bmax
//   A_x = 0 → 得分 0
// 小 L 要在 x∈[l1,r1] 中令上式最大。每个分支是 A_x 的线性函数，
// 极值只可能出现在 A 区间内「正数的最小/最大」与「负数的最小/最大」四个端点，
// 故只需区间极值查询：正数最大/最小、负数最大/最小、B 的最小/最大，外加 0 的存在性。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <algorithm>
#include <vector>

using namespace std;

static const int INF  =  2000000000;   // 比任何 |A_i|,|B_i| 都大
static const int NINF = -2000000000;

// ---------- 快速读入 ----------
static const int BUFSZ = 1 << 20;      // 1 MB；用完即续读，任意输入长度都安全
static char inbuf[BUFSZ];
static size_t inlen = 0, inpos = 0;

static inline int gc() {
    if (inpos >= inlen) {
        inlen = fread(inbuf, 1, (size_t)BUFSZ, stdin);
        inpos = 0;
        if (inlen == 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return neg ? -v : v;
}

// ---------- log2 表 ----------
static vector<int> lgv;
static void initLg(int mx) {
    lgv.assign((size_t)mx + 1, 0);
    for (int i = 2; i <= mx; i++) lgv[i] = lgv[i >> 1] + 1;
}

static int opMax(int a, int b) { return a > b ? a : b; }
static int opMin(int a, int b) { return a < b ? a : b; }

// ---------- 稀疏表（单块连续存储） ----------
template <int (*OP)(int, int)>
struct SparseTable {
    int n = 0, K = 0;
    vector<int> t;                     // t[k*n + i]：区间 [i, i+2^k) 的 OP 值

    void build(const vector<int>& a, int fill) {
        n = (int)a.size();
        K = lgv[n] + 1;
        t.assign((size_t)K * (size_t)n, fill);
        for (int i = 0; i < n; i++) t[(size_t)i] = a[(size_t)i];
        for (int k = 1; k < K; k++) {
            int len = 1 << (k - 1);
            const int* prev = t.data() + (size_t)(k - 1) * (size_t)n;
            int* cur = t.data() + (size_t)k * (size_t)n;
            int lim = n - (1 << k);
            for (int i = 0; i <= lim; i++) cur[i] = OP(prev[i], prev[i + len]);
        }
    }

    int query(int l, int r) const {     // 闭区间 [l, r]
        int k = lgv[r - l + 1];
        const int* row = t.data() + (size_t)k * (size_t)n;
        return OP(row[l], row[r - (1 << k) + 1]);
    }
};

typedef SparseTable<opMax> MaxST;
typedef SparseTable<opMin> MinST;

int main(void) {
    int n = readInt(), m = readInt(), q = readInt();

    vector<int> A((size_t)n), B((size_t)m);
    for (int i = 0; i < n; i++) A[(size_t)i] = readInt();
    for (int i = 0; i < m; i++) B[(size_t)i] = readInt();

    initLg(max(n, m));

    // A 的四张表
    vector<int> posMin((size_t)n, INF), negMax((size_t)n, NINF);
    for (int i = 0; i < n; i++) {
        if (A[(size_t)i] > 0) posMin[(size_t)i] = A[(size_t)i];   // 正数最小值
        if (A[(size_t)i] < 0) negMax[(size_t)i] = A[(size_t)i];   // 负数最大值（最接近 0）
    }
    MaxST stMaxA; stMaxA.build(A, NINF);      // 区间最大值
    MinST stMinA; stMinA.build(A, INF);       // 区间最小值
    MinST stPosMin; stPosMin.build(posMin, INF);    // 正数最小（无正数 → INF）
    MaxST stNegMax; stNegMax.build(negMax, NINF);   // 负数最大（无负数 → NINF）

    // B 的两张表
    MaxST stMaxB; stMaxB.build(B, NINF);
    MinST stMinB; stMinB.build(B, INF);

    // 0 的存在性：前缀计数
    vector<int> zc((size_t)n + 1, 0);
    for (int i = 0; i < n; i++)
        zc[(size_t)i + 1] = zc[(size_t)i] + (A[(size_t)i] == 0 ? 1 : 0);

    for (int qi = 0; qi < q; qi++) {
        int l1 = readInt() - 1, r1 = readInt() - 1;
        int l2 = readInt() - 1, r2 = readInt() - 1;

        int bmin = stMinB.query(l2, r2);
        int bmax = stMaxB.query(l2, r2);

        bool has = false;
        long long best = 0;

        int mxA = stMaxA.query(l1, r1);           // 正数最大
        if (mxA > 0) {
            long long v = (long long)mxA * (long long)bmin;
            if (!has || v > best) { best = v; has = true; }
        }
        int mnA = stMinA.query(l1, r1);           // 负数最小（最负）
        if (mnA < 0) {
            long long v = (long long)mnA * (long long)bmax;
            if (!has || v > best) { best = v; has = true; }
        }
        int mnp = stPosMin.query(l1, r1);         // 正数最小
        if (mnp != INF) {
            long long v = (long long)mnp * (long long)bmin;
            if (!has || v > best) { best = v; has = true; }
        }
        int mxn = stNegMax.query(l1, r1);         // 负数最大（最接近 0）
        if (mxn != NINF) {
            long long v = (long long)mxn * (long long)bmax;
            if (!has || v > best) { best = v; has = true; }
        }
        if (zc[(size_t)r1 + 1] - zc[(size_t)l1] > 0) {
            if (!has || 0LL > best) { best = 0; has = true; }
        }

        printf("%lld\n", best);
    }
    return 0;
}
