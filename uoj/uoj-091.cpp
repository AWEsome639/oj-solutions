// UOJ #91. 【集训队互测2015】最大异或和
// 标准 IO，需要 main。
//
// 模型：
//   维护差分 d_i = a_i xor a_{i+1} (1<=i<n)。
//   span{a_1..a_n} == span{a_1, d_1, ..., d_{n-1}}  （互相线性表出）
//   · 操作 1（区间异或 w）：只有 a_1, d_{x-1}, d_y 三个生成元变化
//   · 操作 2（区间赋值为 w）：d_x..d_{y-1} 全变 0（非零位置用 set 摊还清空），
//     d_{x-1} = a_{x-1} xor w, d_y = w xor a_{y+1}；a_1 若 x==1 变 w
//   故每个生成元的值只在 O(1) 个时刻改动 => 生成元取值区间总数 O(n + q)。
// 查询：离线时间戳线性基（每个向量带“死亡时刻”，同一主元保留死亡最晚者），
//   在时刻 t 只用死亡 > t 的向量做贪心，即得当前所有生成元的最大异或子集。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <set>
#include <algorithm>

static const int MAXW = 32;    // m <= 2000 -> ceil(2000/64) = 32 words
static const int MAXN = 2005;
static const int MAXIV = 40000; // 保守上界：n + O(q) 个取值区间

typedef unsigned long long u64;

static int n, m, qn;
static int W;                  // used words

static inline void bs_zero(u64 *a) { for (int i = 0; i < W; i++) a[i] = 0; }
static inline void bs_copy(u64 *d, const u64 *s) { for (int i = 0; i < W; i++) d[i] = s[i]; }
static inline void bs_xor(u64 *d, const u64 *s) { for (int i = 0; i < W; i++) d[i] ^= s[i]; }
static inline bool bs_any(const u64 *a) { for (int i = 0; i < W; i++) if (a[i]) return true; return false; }
static inline int bs_high(const u64 *a) {
    for (int i = W - 1; i >= 0; i--) if (a[i]) return i * 64 + 63 - __builtin_clzll(a[i]);
    return -1;
}
static inline bool bs_get(const u64 *a, int p) { return (a[p >> 6] >> (p & 63)) & 1ULL; }
static inline bool bs_eq(const u64 *a, const u64 *b) { for (int i = 0; i < W; i++) if (a[i] != b[i]) return false; return true; }

// 生成元槽位：slot 0 = a_1，slot i (1<=i<=n-1) = d_i
static u64 slot[MAXN][MAXW];
static u64 fen[MAXN][MAXW];    // 差分数组的异或 Fenwick，用于取回 a_k
static int bst[MAXN];          // 当前值的出生时刻，-1 = 当前值未开启区间
static u64 a1v[MAXW];          // == slot[0]，仅便于阅读

static int opT[MAXN], opX[MAXN], opY[MAXN];
static u64 opW[MAXN][MAXW];

// 生成元取值区间
static int ivBirth[MAXIV], ivDeath[MAXIV];
static u64 ivVal[MAXIV][MAXW];
static int ivCnt = 0;

static void add_interval(int birth, int death, const u64 *v) {
    ivBirth[ivCnt] = birth; ivDeath[ivCnt] = death;
    bs_copy(ivVal[ivCnt], v);
    ivCnt++;
}

// ---- Fenwick over d[1..n-1]，xor ----
static void fen_update(int i, const u64 *delta) {
    for (int j = i; j <= n; j += j & (-j)) bs_xor(fen[j], delta);
}
// xor of d[1..i]
static void fen_prefix(int i, u64 *out) {
    bs_zero(out);
    for (int j = i; j > 0; j -= j & (-j)) bs_xor(out, fen[j]);
}

// 令 slot s 的新值为 v（同时维护 Fenwick、区间记录）
static void set_slot(int s, const u64 *v, int t, std::set<int> &nz) {
    u64 old[MAXW];
    bs_copy(old, slot[s]);
    if (bs_eq(old, v)) return;              // 新值等于旧值：不产生区间（含 0 -> 0）
    // 关闭旧区间
    if (bst[s] >= 0) { add_interval(bst[s], t, old); bst[s] = -1; }
    bs_copy(slot[s], v);
    if (s == 0) {
        bs_copy(a1v, v);
    } else {
        u64 delta[MAXW];
        for (int i = 0; i < W; i++) delta[i] = old[i] ^ v[i];
        fen_update(s, delta);
        if (bs_any(v)) nz.insert(s); else nz.erase(s);
    }
    if (bs_any(v)) bst[s] = t;
}

static void read_val(u64 *v) {
    static char buf[4100];
    if (scanf("%s", buf) != 1) { fprintf(stderr, "read error\n"); exit(1); }
    bs_zero(v);
    int L = (int)strlen(buf);
    if (L > m) L = m;
    for (int k = 0; k < L; k++) if (buf[k] == '1') {
        int bit = L - 1 - k;                 // 首位为最高位
        if (bit >> 6 < MAXW) v[bit >> 6] |= 1ULL << (bit & 63);
    }
}

// ---- 时间戳线性基 ----
static u64 bas[MAXN][MAXW];
static int bdeath[MAXN];
static bool bhas[MAXN];

static void basis_insert(u64 *x, int death) {
    u64 tmp[MAXW];
    for (;;) {
        int h = bs_high(x);
        if (h < 0) return;
        if (!bhas[h]) { bs_copy(bas[h], x); bdeath[h] = death; bhas[h] = true; return; }
        if (bdeath[h] < death) {
            bs_copy(tmp, bas[h]); bs_copy(bas[h], x); bs_copy(x, tmp);
            int td = bdeath[h]; bdeath[h] = death; death = td;
        }
        bs_xor(x, bas[h]);
    }
}

static void answer(int t, u64 *ans) {
    bs_zero(ans);
    for (int h = m - 1; h >= 0; h--) {
        if (bhas[h] && bdeath[h] > t && !bs_get(ans, h)) bs_xor(ans, bas[h]);
    }
}

static char outbuf[4200];

int main() {
    if (scanf("%d %d %d", &n, &m, &qn) != 3) return 1;
    if (n < 1 || m < 1) return 1;
    if (((m + 63) >> 6) > MAXW) { fprintf(stderr, "m too large\n"); return 1; }
    W = (m + 63) >> 6;

    // 读入 a_1..a_n
    static u64 aval[MAXN][MAXW];
    for (int i = 1; i <= n; i++) read_val(aval[i]);

    // 初始生成元
    bs_copy(slot[0], aval[1]);
    bs_copy(a1v, aval[1]);
    memset(bst, -1, sizeof(bst));
    memset(fen, 0, sizeof(fen));
    std::set<int> nz;
    if (bs_any(slot[0])) bst[0] = 0;
    for (int i = 1; i <= n - 1; i++) {
        u64 t[MAXW];
        for (int k = 0; k < W; k++) t[k] = aval[i][k] ^ aval[i + 1][k];
        bs_copy(slot[i], t);
        if (bs_any(t)) { bst[i] = 0; nz.insert(i); fen_update(i, t); }
    }

    // 读入操作
    static char tb[4100];
    for (int t = 1; t <= qn; t++) {
        if (scanf("%s", tb) != 1) return 1;
        int type = atoi(tb);
        opT[t] = type;
        if (type == 1 || type == 2) {
            if (scanf("%d %d", &opX[t], &opY[t]) != 2) return 1;
            read_val(opW[t]);
        }
    }

    // 逐操作模拟生成元
    for (int t = 1; t <= qn; t++) {
        int type = opT[t];
        if (type == 1) {
            int x = opX[t], y = opY[t];
            if (x == 1) {
                u64 nv[MAXW];
                for (int k = 0; k < W; k++) nv[k] = slot[0][k] ^ opW[t][k];
                set_slot(0, nv, t, nz);
            }
            if (x >= 2) {
                u64 nv[MAXW];
                for (int k = 0; k < W; k++) nv[k] = slot[x - 1][k] ^ opW[t][k];
                set_slot(x - 1, nv, t, nz);
            }
            if (y <= n - 1) {
                u64 nv[MAXW];
                for (int k = 0; k < W; k++) nv[k] = slot[y][k] ^ opW[t][k];
                set_slot(y, nv, t, nz);
            }
        } else if (type == 2) {
            int x = opX[t], y = opY[t];
            u64 lv[MAXW], rv[MAXW];   // a_{x-1}, a_{y+1}
            bs_zero(lv); bs_zero(rv);
            if (x >= 2) {
                u64 pf[MAXW];
                fen_prefix(x - 2, pf);
                for (int k = 0; k < W; k++) lv[k] = slot[0][k] ^ pf[k];
            }
            if (y <= n - 1) {
                u64 pf[MAXW];
                fen_prefix(y, pf);
                for (int k = 0; k < W; k++) rv[k] = slot[0][k] ^ pf[k];
            }
            // 区间内部差分归零
            if (y - 1 >= x) {
                std::set<int>::iterator it = nz.lower_bound(x);
                while (it != nz.end() && *it <= y - 1) {
                    int s = *it++;
                    u64 z[MAXW]; bs_zero(z);
                    set_slot(s, z, t, nz);
                }
            }
            if (x == 1) set_slot(0, opW[t], t, nz);
            if (x >= 2) {
                u64 nv[MAXW];
                for (int k = 0; k < W; k++) nv[k] = lv[k] ^ opW[t][k];
                set_slot(x - 1, nv, t, nz);
            }
            if (y <= n - 1) {
                u64 nv[MAXW];
                for (int k = 0; k < W; k++) nv[k] = opW[t][k] ^ rv[k];
                set_slot(y, nv, t, nz);
            }
        }
    }
    // 收尾区间
    for (int s = 0; s <= n - 1; s++)
        if (bst[s] >= 0) add_interval(bst[s], qn + 1, slot[s]);

    // 按出生时刻排序后顺序插入
    static int ord[MAXIV];
    for (int i = 0; i < ivCnt; i++) ord[i] = i;
    std::sort(ord, ord + ivCnt, [](int a, int b) { return ivBirth[a] < ivBirth[b]; });

    int ptr = 0;
    for (int t = 1; t <= qn; t++) {
        while (ptr < ivCnt && ivBirth[ord[ptr]] < t) {
            int id = ord[ptr++];
            u64 x[MAXW];
            bs_copy(x, ivVal[id]);
            basis_insert(x, ivDeath[id]);
        }
        if (opT[t] == 3) {
            u64 ans[MAXW];
            answer(t, ans);
            int p = 0;
            for (int h = m - 1; h >= 0; h--) outbuf[p++] = (char)('0' + (int)bs_get(ans, h));
            outbuf[p++] = '\n';
            fwrite(outbuf, 1, p, stdout);
        }
    }
    return 0;
}
