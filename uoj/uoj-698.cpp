// UOJ #698 【候选队互测2022】枪打出头鸟
// 提交形态判定：附件只有 ex_lb1.in/out、ex_lb2.in/out（无 xxx.h、无 grader.cpp、无 1 字节 input1.txt），
// 题页无 51 组 radio => 标准 IO，必须有 main。
//
// 模型：可重集能表示 x <=> x 属于元素集合的 GF(2) 线性张成（重数无用，a^a=0；k=0 给出 0 也可表示）。
// 记 V_i = span(A_i)，W_i = V_1 ∩ V_2 ∩ ... ∩ V_i。
//   x 能通过前 i 个集合 <=> x ∈ W_i（随 i 单调下降的子空间链）。
//   ans(x) = min{i : x ∉ V_i} = 第一个使 x ∉ W_i 的块的首编号；若全通过则 n+1。
// 链每真下降一次维数至少减 1 => 至多 65 个不同块（块记 [l,r] 与子空间）。
// 建一条共享标架基 v_0..v_63（内层块先占前缀），使块 j 恰为 span(v_0..v_{D_j-1})；
// 取对偶线性泛函 f_i（f_i(v_j)=delta_ij），单次询问只需 64 次 parity(x & f_i)：
//   hh = max{i+1 : f_i(x)=1}，则 x ∈ 块 j <=> hh <= D_j，再查预计算表给出答案。
#include <cstdio>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <vector>
#include <algorithm>

typedef uint64_t u64;
typedef std::size_t usize;

static const int MAXB = 64;

static inline int highBit(u64 x) {          // 最高位下标，要求 x != 0
    return 63 - __builtin_clzll(x);
}

// 高位优先的线性基：b[p] != 0 表示最高位为 p 的基向量存在
static inline bool basisInsert(u64 *b, u64 v) {
    while (v) {
        int p = highBit(v);
        if (b[p]) v ^= b[p];
        else { b[p] = v; return true; }
    }
    return false;
}

// 贪心约化：返回 0 <=> x 在张成内（够用且便宜，但结果不是规范代表，不可跨元素线性组合！）
static inline u64 residual(const u64 *b, u64 x) {
    while (x) {
        int p = highBit(x);
        if (!b[p]) return x;
        x ^= b[p];
    }
    return 0;
}

// 规范投影：把所有 pivot 位从高到低清掉，得到 (x + span) 中唯一"pivot 位全 0"的代表。
// 该映射是线性的（这是交空间计算的前提），代价 = pivot 个数。
static inline u64 canonReduce(const u64 *b, const int *pv, int pc, u64 x) {
    for (int t = 0; t < pc; ++t) {
        int p = pv[t];
        if ((x >> p) & 1u) x ^= b[p];
    }
    return x;
}

static inline int basisCount(const u64 *b) {
    int c = 0;
    for (int i = 0; i < MAXB; ++i) if (b[i]) ++c;
    return c;
}

// ---------------- 快速读写 ----------------
static const usize IBUF_SZ = 1u << 20;
static const usize OBUF_SZ = 1u << 20;
static unsigned char ibuf[IBUF_SZ];
static usize ipos = 0, ilen = 0;
static char obuf[OBUF_SZ];
static usize opos = 0;

static inline int readChar() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, IBUF_SZ, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)ibuf[ipos++];
}

static inline u64 readU64() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    u64 x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10u + (u64)(c - '0');
        c = readChar();
    }
    return x;
}

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

static inline void writeNumNL(u64 x) {
    char tmp[24];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    while (x) { tmp[n++] = (char)('0' + (int)(x % 10u)); x /= 10u; }
    if (opos + 25 > OBUF_SZ) flushOut();
    while (n > 0) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

struct Block {
    int l, r;      // 覆盖的集合编号区间 [l, r]
    u64 b[MAXB];   // 该块 W 的线性基（高位优先）
};

int main() {
    u64 nRaw = readU64();
    u64 Q = readU64();
    if (nRaw == 0) { flushOut(); return 0; }   // 题面保证 n >= 1，防御性处理
    int n = (int)nRaw;

    std::vector<Block> blocks;
    blocks.reserve(70);

    u64 wb[MAXB];
    memset(wb, 0, sizeof(wb));
    int blStart = 1;

    u64 ws[MAXB];      // W 的基向量
    u64 deps[MAXB];    // 依赖掩码
    u64 vb[MAXB];      // 当前集合的基
    int vpv[MAXB];     // 当前集合的 pivot 列表（降序）
    u64 eb[MAXB], em[MAXB];
    u64 nb[MAXB];

    for (int i = 1; i <= n; ++i) {
        int K = (int)readU64();
        memset(vb, 0, sizeof(vb));
        for (int t = 0; t < K; ++t) {
            u64 v = readU64();
            basisInsert(vb, v);
        }
        if (i == 1) {
            memcpy(wb, vb, sizeof(wb));         // W_1 = V_1
            continue;
        }
        int wc = basisCount(wb);
        if (wc == 0) continue;                  // W 已塌成 {0}，之后的交还是 {0}

        int vpc = 0;
        for (int p = MAXB - 1; p >= 0; --p) if (vb[p]) vpv[vpc++] = p;

        int wc2 = 0;
        for (int p = MAXB - 1; p >= 0; --p) if (wb[p]) ws[wc2++] = wb[p];

        memset(eb, 0, sizeof(eb));
        memset(em, 0, sizeof(em));
        int nd = 0;
        for (int j = 0; j < wc2; ++j) {
            u64 y = canonReduce(vb, vpv, vpc, ws[j]);   // 线性 => 可以逐基向量做
            u64 m = (u64)1 << j;
            bool inserted = false;
            while (y) {
                int p = highBit(y);
                if (eb[p]) { y ^= eb[p]; m ^= em[p]; }
                else { eb[p] = y; em[p] = m; inserted = true; break; }
            }
            if (!inserted) deps[nd++] = m;      // 依赖 <=> 该组合落在交里
        }
        if (nd < wc2) {                          // 真的缩小了（nd 就是交的维数）
            Block old;
            old.l = blStart; old.r = i - 1;
            memcpy(old.b, wb, sizeof(wb));
            blocks.push_back(old);

            memset(nb, 0, sizeof(nb));
            for (int t = 0; t < nd; ++t) {
                u64 x = 0, m = deps[t];
                while (m) { int j = __builtin_ctzll(m); m &= m - 1; x ^= ws[j]; }
                basisInsert(nb, x);
            }
            memcpy(wb, nb, sizeof(nb));
            blStart = i;
        }
    }
    {
        Block last;
        last.l = blStart; last.r = n;
        memcpy(last.b, wb, sizeof(wb));
        blocks.push_back(last);
    }

    int k = (int)blocks.size();

    // ---- 共享标架基：先内层（最小子空间），逐层外扩，最后补满整个空间 ----
    u64 flagEch[MAXB];
    memset(flagEch, 0, sizeof(flagEch));
    u64 flag[MAXB];
    int fn = 0;
    int Dvals[70];
    for (int j = k - 1; j >= 0; --j) {
        for (int p = MAXB - 1; p >= 0; --p) {
            if (!blocks[j].b[p]) continue;
            u64 y = residual(flagEch, blocks[j].b[p]);
            if (y) { flag[fn++] = y; basisInsert(flagEch, y); }
        }
        Dvals[j] = fn;                       // 块 j = span(flag[0..Dvals[j]-1])
    }
    for (int bit = 0; bit < MAXB && fn < MAXB; ++bit) {
        u64 y = residual(flagEch, (u64)1 << bit);
        if (y) { flag[fn++] = y; basisInsert(flagEch, y); }
    }
    while (fn < MAXB) { flag[fn] = (u64)1 << fn; ++fn; }   // 防御性兜底（正常走不到）

    // ---- 求对偶泛函 f_i：f_i(flag[j]) = delta_ij ----
    u64 R[MAXB], N[MAXB];
    for (int row = 0; row < MAXB; ++row) {
        u64 r = 0;
        for (int j = 0; j < MAXB; ++j) if ((flag[j] >> row) & 1u) r |= (u64)1 << j;
        R[row] = r;
        N[row] = (u64)1 << row;
    }
    int prowOfCol[MAXB];
    for (int c = 0; c < MAXB; ++c) prowOfCol[c] = -1;
    int nxt = 0;
    for (int col = 0; col < MAXB && nxt < MAXB; ++col) {
        int sel = -1;
        for (int r = nxt; r < MAXB; ++r) if ((R[r] >> col) & 1u) { sel = r; break; }
        if (sel < 0) continue;
        std::swap(R[sel], R[nxt]);
        std::swap(N[sel], N[nxt]);
        for (int r = 0; r < MAXB; ++r)
            if (r != nxt && ((R[r] >> col) & 1u)) { R[r] ^= R[nxt]; N[r] ^= N[nxt]; }
        prowOfCol[col] = nxt;
        ++nxt;
    }
    u64 frow[MAXB];
    for (int i = 0; i < MAXB; ++i) {
        int pr = prowOfCol[i];
        frow[i] = (pr >= 0) ? N[pr] : 0;
    }

    // ---- 每档 hh 对应答案 ----
    u64 ansFor[MAXB + 1];
    for (int hh = 0; hh <= MAXB; ++hh) {
        u64 a = (u64)n + 1;
        for (int j = 0; j < k; ++j) {
            if (Dvals[j] < hh) { a = (u64)blocks[j].l; break; }
        }
        ansFor[hh] = a;
    }

    for (u64 q = 0; q < Q; ++q) {
        u64 x = readU64();
        int hh = 0;
        for (int i = MAXB - 1; i >= 0; --i) {
            if (__builtin_parityll(frow[i] & x)) { hh = i + 1; break; }
        }
        writeNumNL(ansFor[hh]);
    }
    flushOut();
    return 0;
}
