// UOJ #681 【UR #22】月球列车
// 标准 IO + main。求 XOR_{i=1..n} (a_i + x)，m 次询问在线加密。
//
// ── 模型（先写模型，再写代码）──────────────────────────────────────────
//   记 c_d(i) 为「a_i + x 进入第 d 位的进位」，则
//       bit_d(a_i + x) = a_d(i) XOR x_d XOR c_d(i)
//   对 i 取异或（按位独立，异或可逐位求和）：
//       bit_d(ans) = X_d XOR (x_d AND [n 为奇]) XOR P_d
//       X_d = bit_d( XOR_i a_i )                       // 一遍异或即可
//       P_d = parity( #{i : c_d(i) = 1} )
//   c_d(i)=1  <=>  (a_i mod 2^d) + (x mod 2^d) >= 2^d
//            <=>  (a_i mod 2^d) >= 2^d - (x mod 2^d)
//   令 L_d = sorted{ a_i mod 2^d }，则
//       cnt_d = n - lower_bound(L_d, 2^d - (x mod 2^d))        // 取 T = 2^d 时自然为 0
//   a_i, x < 2^60  =>  a_i + x < 2^61，答案只有 0..60 共 61 位。
//
// ── 实现 ───────────────────────────────────────────────────────────────
//   预处理 O(60n)：按 bit(d-1) 稳定划分，逐级得到 L_d（60 个有序数组）。
//   每次询问 61 位，逐位求 cnt_d：
//     d <= 14        直查前缀计数表 cum[d]（2^d 项，共 2^15 项）
//     14 < d <= 60   先查 2^14 桶的下标表 IDX[d]，再在桶内二分（桶宽 ~n/16384）
//   空间：L_d 约 46*8n B + 桶表约 3 MB + 直查表 128 KB。
//   复杂度 O(60n + m*(46*~5))。3s / 512MB。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

typedef unsigned long long u64;
typedef unsigned int u32;

static const int DBITS = 14;        // d <= DBITS 用直查表
static const int KB = 14;           // 桶数 2^KB
static const int BMAX = 1 << KB;

// ---------------- 快速输入（只读 stdin） ----------------
static const int IBUF = 1 << 16;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readU(u64 &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    u64 v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (u64)(c - '0'); c = gc(); }
    out = v;
    return true;
}

// ---------------- 输出缓冲 ----------------
static char obuf[1 << 20];
static int olen = 0;
static inline void oflush() {
    if (olen) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
}
static inline void outU(u64 v) {
    char tmp[24];
    int k = 0;
    if (!v) tmp[k++] = '0';
    while (v) { tmp[k++] = (char)('0' + (int)(v % 10)); v /= 10; }
    if (olen + k + 1 > (int)sizeof(obuf)) oflush();
    while (k) obuf[olen++] = tmp[--k];
    obuf[olen++] = '\n';
}

// ---------------- 桶内二分 ----------------
static inline int lowerBoundRange(const u64 *A, int lo, int hi, u64 T) {
    while (lo < hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (A[mid] < T) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int main() {
    u64 n64, m64, t64;
    if (!readU(n64) || !readU(m64) || !readU(t64)) return 0;
    if (n64 > 250000ULL || m64 > 250000ULL) { fprintf(stderr, "input exceeds limits\n"); abort(); }
    int n = (int)n64, m = (int)m64, t = (int)t64;

    std::vector<u64> a((size_t)n);
    u64 xall = 0;
    for (int i = 0; i < n; i++) { readU(a[(size_t)i]); xall ^= a[(size_t)i]; }

    // ---- 直查表：cum[d][t] = #{ i : (a_i mod 2^d) <= t }，d=1..DBITS ----
    std::vector<std::vector<u32> > cum((size_t)DBITS + 1);
    // ---- 有序数组 L[d]（d > DBITS）----
    std::vector<std::vector<u64> > L((size_t)61);

    {
        std::vector<u32> cur((size_t)n), nxt((size_t)n);
        std::vector<u32> tmpcnt;
        for (int i = 0; i < n; i++) cur[(size_t)i] = (u32)i;
        for (int d = 1; d <= 60; d++) {
            u64 mask = (1ULL << d) - 1ULL;
            u64 bit = 1ULL << (d - 1);
            int z = 0;
            for (int i = 0; i < n; i++) if (!(a[cur[(size_t)i]] & bit)) z++;
            int p0 = 0, p1 = z;
            for (int i = 0; i < n; i++) {
                u32 id = cur[(size_t)i];
                if (a[id] & bit) nxt[(size_t)(p1++)] = id; else nxt[(size_t)(p0++)] = id;
            }
            cur.swap(nxt);
            if (d <= DBITS) {
                // 由 cur 直接统计前缀计数（值域 2^d）
                tmpcnt.assign((size_t)1 << d, 0);
                for (int i = 0; i < n; i++) tmpcnt[(size_t)(a[cur[(size_t)i]] & mask)]++;
                u32 run = 0;
                for (size_t v = 0; v < tmpcnt.size(); v++) { run += tmpcnt[v]; tmpcnt[v] = run; }
                cum[d].swap(tmpcnt);        // cum[d][t] = #{low_d <= t}，末项应 == n
            } else {
                L[d].resize((size_t)n);
                u64 *dst = L[d].data();
                for (int i = 0; i < n; i++) dst[i] = a[cur[(size_t)i]] & mask;
            }
        }
    }

    // ---- 桶下标表 IDX[d]：IDX[d][b] = #{ low_d < b<<(d-KB) } ----
    std::vector<std::vector<u32> > IDX((size_t)61);
    for (int d = DBITS + 1; d <= 60; d++) {
        const u64 *A = L[d].data();
        IDX[d].resize((size_t)BMAX + 2);
        u32 *ix = IDX[d].data();
        int p = 0;
        for (int b = 0; b <= BMAX; b++) {
            u64 thr = ((u64)b) << (d - KB);
            while (p < n && A[p] < thr) p++;
            ix[b] = (u32)p;
        }
        ix[BMAX + 1] = (u32)n;
    }

    const u64 nOdd = (u64)(n & 1);
    u64 lastans = 0;
    for (int q = 0; q < m; q++) {
        u64 vp;
        if (!readU(vp)) abort();                 // 输入不足：不静默截断
        u64 x = vp;
        if (t) x ^= (lastans >> 20);

        u64 ans = (xall & 1ULL) ^ ((x & 1ULL) & nOdd);       // d = 0：无进位
        for (int d = 1; d <= DBITS; d++) {
            u64 mask = (1ULL << d) - 1ULL;
            u64 xlow = x & mask;
            u64 le = (u64)cum[d][(size_t)((~xlow) & mask)];  // #{low_d <= 2^d-1-xlow}
            u64 cntpar = (u64)((n - (int)le) & 1);
            u64 b = ((xall >> d) & 1ULL) ^ (((x >> d) & 1ULL) & nOdd) ^ cntpar;
            ans |= (b << d);
        }
        for (int d = DBITS + 1; d <= 60; d++) {
            u64 mask = (1ULL << d) - 1ULL;
            u64 T = (1ULL << d) - (x & mask);                // in [1, 2^d]
            const u32 *ix = IDX[d].data();
            int b = (int)(T >> (d - KB));                    // 0..BMAX
            int lo = (int)ix[b], hi = (int)ix[b + 1];
            int pos = lowerBoundRange(L[d].data(), lo, hi, T);
            u64 cntpar = (u64)((n - pos) & 1);
            u64 bbit = ((xall >> d) & 1ULL) ^ (((x >> d) & 1ULL) & nOdd) ^ cntpar;
            ans |= (bbit << d);
        }
        lastans = ans;
        outU(ans);
    }
    oflush();
    return 0;
}
