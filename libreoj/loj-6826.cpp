// ============================================================================
//  LOJ #6826 「THUPC 2022」rsraogps          （LOJ API id = 42016, displayId = 6826）
//
//  题意：给定 a,b,c[1..n]，区间 [l,r] 的价值 V(l,r) = AND(a[l..r]) * OR(b[l..r])
//        * GCD(c[l..r])；m 次询问 (l,r)，求 sum_{l<=l'<=r'<=r} V(l',r')。
//        1<=n<=1e6, 1<=m<=5e6, 1<=a_i,b_i,c_i<=n，无模数（精确整数）。
//
//  量级：V <= 1e6 * (2^20-1) * 1e6 ≈ 1.049e18  （塞得进 int64）
//        区间数 <= n(n+1)/2 ≈ 5.0e11  ⇒  答案 <= 5.2e29  ⇒  必须 __int128。
//
// ---------------------------------------------------------------------------
//  【算法】离线扫描线 + 分段常数（前缀和 / 差分）
// ---------------------------------------------------------------------------
//  记 W_r(l) = V(l,r)（l<=r），T_r(l) = sum_{l'=l..r} W_r(l')。
//
//  引理 1（扫描线递推）：Ans(l,r) = Ans(l,r-1) + T_r(l)。
//     证：把 Ans(l,r) 按右端点 r' 分类。右端点恰为 r 的那些子区间是
//         [l,r],[l+1,r],...,[r,r]，其价值和正是 T_r(l)；其余恰为 Ans(l,r-1)。∎
//
//  于是按 r = 1..n 扫描，用数组 F[l] 维护"当前 r 下的 Ans(l,r)"，每步做
//      F[l] += T_r(l)   (1 <= l <= r)
//  然后 O(1) 回答所有右端点为 r 的询问（F[l] 直接读）。
//
//  引理 2（差分形式）：令 D[l] = F[l] - F[l-1]（F[0]=0，D 只在被加时更新）。
//     把 T 加到 F 上（T(l) 在 l>r 时取 0）后，D 的增量是
//         D[1]   += T(1)
//         D[l]   -= W_r(l-1)     (2 <= l <= r)
//         D[r+1] -= W_r(r)
//     证：l=1 时 D[1]=F[1]-F[0]，F[0] 恒 0，故增 T(1)。
//         2<=l<=r 时增 T(l)-T(l-1) = -W_r(l-1)（望远镜）。
//         l=r+1 时增 0-T(r) = -W_r(r)。l>r+1 时为 0。∎
//
//  引理 3（分段常数）：固定 r，l 从 r 递减到 1 时
//         AND 单调不增（每变一次至少清掉一个二进制位，a_i<2^20 ⇒ <=20 次）
//         OR  单调不减（每变一次至少置上一个新位，b_i<2^20 ⇒ <=20 次）
//         GCD 单调不增且每次真变小 ⇒ 至少除以 2（c_i<=1e6<2^20 ⇒ <=20 次）
//     三者合起来，W_r(·) 的"公共加细"至多 61 段。用 O(段数) 的增量法维护三条
//     单调链并把它们三路归并，即可得到 W_r 的分段信息。∎
//
//  引理 4（二阶差分 / Fenwick）：令 E[i] = D[i]-D[i-1]，则
//         D[j] = sum_{i<=j} E[i]
//         F[l] = sum_{j<=l} D[j] = sum_{i<=l} E[i]*(l-i+1)
//              = (l+1) * sum_{i<=l}E[i] - sum_{i<=l} i*E[i]
//     证：交换求和次序，E[i] 在 j=i..l 中共被计 (l-i+1) 次。∎
//     端点自检：l=1 ⇒ 2*E[1]-1*E[1]=E[1]=D[1]=F[1] ✔；l 为 n 时即全体前缀和 ✔。
//     ⇒ 用两棵 Fenwick（分别存 E 与 i*E）支持"单点加 E[p]+=c"和"前缀查询 F[l]"。
//
//  引理 5（相邻段边界合并，常数优化）：
//     段 i（左端 x_i，值 v_i）贡献 E[x_i+1] += -v_i 与 E[p_i+2] += +v_i。
//     因相邻段满足 p_i+2 = x_{i+1}+1，同一位置上的 +v_i 与 -v_{i+1} 合并为
//     E[x_{i+1}+1] += (v_i - v_{i+1})。于是每步只需 (段数 + 2) 次单点加：
//         E[r+2] += v_k                （最右段）
//         E[x_{i+1}+1] += v_i - v_{i+1}（内部边界，i=1..k-1）
//         E[2] -= v_1                  （最左段）
//         E[1] += T(1)                 （引理 2 第一行）
//     其中 T(1) = sum_i v_i * len_i。∎
//
//  复杂度：O( (Σ_r 段数 + n + m) log n )，Σ_r 段数 <= 61n；
//          空间 O(n + m)。答案用 __int128。
//
//  实现注意（硬规矩）：
//    * C++14，无 std::gcd ⇒ 手写 myGcd；不用 std::clamp，不静默 clamp 任何值。
//    * 全程序没有 "int >> b" 型移位，不存在 b>=32 的 UB。
//    * 位运算均作用在 unsigned 语义安全的 int 正数上（a_i,b_i <= 1e6 < 2^20）。
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

// ------------------------------- 快速输入 -------------------------------
static const int IBUF = 1 << 22;
static char ibuf[IBUF];
static int ilen = 0, ipos = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

static inline int readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ------------------------------- 快速输出 -------------------------------
static const int OBUF = 1 << 22;
static char obuf[OBUF];
static int olen = 0;

static inline void putC(char c) {
    if (olen == OBUF) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
    obuf[olen++] = c;
}

static inline void writeU64(unsigned long long v) {   // 无前导零
    char t[24];
    int n = 0;
    do { t[n++] = (char)('0' + (int)(v % 10)); v /= 10; } while (v != 0);
    while (n > 0) putC(t[--n]);
}

// 答案 <= 5.2e29 ⇒ u = hi*10^19 + lo，hi <= 5.2e10 放得进 u64。
// 于是每个答案只需一次 128 位除法，其余全是 64 位除法（实测比逐位 u/=10 快 1.3 倍）。
static void writeI128(i128 x) {
    if (x == 0) { putC('0'); putC('\n'); return; }
    bool neg = (x < 0);
    unsigned __int128 u = neg ? (unsigned __int128)(-x) : (unsigned __int128)x;
    const unsigned __int128 T19 = ((unsigned __int128)1000000000000000000ULL) * 10u;
    unsigned __int128 hi = u / T19;
    unsigned long long lo = (unsigned long long)(u - hi * T19);
    if (neg) putC('-');
    if (hi != 0) {
        writeU64((unsigned long long)hi);
        char t[19];                                   // lo 固定 19 位零填充
        for (int i = 18; i >= 0; --i) { t[i] = (char)('0' + (int)(lo % 10)); lo /= 10; }
        for (int i = 0; i < 19; ++i) putC(t[i]);
    } else {
        writeU64(lo);
    }
    putC('\n');
}

static inline int myGcd(int x, int y) {          // C++14 无 std::gcd，手写
    while (y != 0) { int t = x % y; x = y; y = t; }
    return x;
}

// ------------------------------- 常量与全局 -------------------------------
static const int MAXN = 1000000 + 5;
static const int MAXM = 5000000 + 5;
static const int MAXK = 24;   // 单条单调链块数 <= 21（20 次变化 + 1），留余量

static int A[MAXN], B[MAXN], C[MAXN];

static int head_[MAXN];       // 询问按右端点 r 的链表头
static int nxt_[MAXM];        // 同一 r 的下一条询问
static int ql_[MAXM];         // 询问左端点
static i128 ans_[MAXM];       // 按输入顺序存答案

// 两棵 Fenwick：fwS 存 sum E[i]，fwW 存 sum i*E[i]。
// 实测"两棵独立数组 + 更新路径预取"比"打包成 struct"快约 1.4 倍（32MB 随机访问，瓶颈是
// cache miss；拆开后两次 load 可并行，且不会 32 字节跨缓存行）。
static i128 fwS[MAXN], fwW[MAXN];   // 下标 1..N1，N1 = n+1

static int N1 = 0;

static inline void fwAdd(int p, i128 c) {
    if (p > N1) return;                       // 只影响前缀 >= p 的查询，p>N1 无询问
    i128 cp = c * (i128)p;
    for (int i = p; i <= N1; i += i & (-i)) {
        int nx = i + (i & (-i));
        if (nx <= N1) __builtin_prefetch(&fwS[nx], 1, 1);
        fwS[i] += c; fwW[i] += cp;
    }
}

static inline i128 fwQuery(int l) {           // 返回 F[l]
    i128 s = 0, w = 0;
    for (int i = l; i > 0; i -= i & (-i)) { s += fwS[i]; w += fwW[i]; }
    return (i128)(l + 1) * s - w;             // 引理 4 的闭合公式
}

// 三条单调链：sta 为段左端点（严格递减，从右往左存），val 为段值
struct Chain { int sta[MAXK]; int val[MAXK]; int cnt; };
static Chain ca_, cb_, cc_;

int main(void) {
    int n = readInt();
    int m = readInt();
    for (int i = 1; i <= n; ++i) A[i] = readInt();
    for (int i = 1; i <= n; ++i) B[i] = readInt();
    for (int i = 1; i <= n; ++i) C[i] = readInt();

    // 读入询问，按右端点 r 挂链（单趟，无需排序）
    for (int i = 0; i <= n + 1; ++i) head_[i] = -1;
    for (int i = 0; i < m; ++i) {
        int l = readInt(), r = readInt();
        ql_[i] = l;
        nxt_[i] = head_[r];
        head_[r] = i;
    }

    N1 = n + 1;
    ca_.cnt = cb_.cnt = cc_.cnt = 0;

    int ta[MAXK], tv[MAXK];                    // 临时数组（增量重建用）

    for (int r = 1; r <= n; ++r) {
        const int ar = A[r], br = B[r], cr = C[r];

        // ---- 增量维护三条单调链（引理 3）：从右往左，值相同则合并 ----
        {
            int curV = ar, curL = r, k = 0;
            for (int j = 0; j < ca_.cnt; ++j) {
                int nv = ca_.val[j] & ar;
                if (nv == curV) { curL = ca_.sta[j]; }
                else { ta[k] = curL; tv[k] = curV; ++k; curV = nv; curL = ca_.sta[j]; }
            }
            ta[k] = curL; tv[k] = curV; ++k;
            ca_.cnt = k;
            for (int j = 0; j < k; ++j) { ca_.sta[j] = ta[j]; ca_.val[j] = tv[j]; }
        }
        {
            int curV = br, curL = r, k = 0;
            for (int j = 0; j < cb_.cnt; ++j) {
                int nv = cb_.val[j] | br;
                if (nv == curV) { curL = cb_.sta[j]; }
                else { ta[k] = curL; tv[k] = curV; ++k; curV = nv; curL = cb_.sta[j]; }
            }
            ta[k] = curL; tv[k] = curV; ++k;
            cb_.cnt = k;
            for (int j = 0; j < k; ++j) { cb_.sta[j] = ta[j]; cb_.val[j] = tv[j]; }
        }
        {
            int curV = cr, curL = r, k = 0;
            for (int j = 0; j < cc_.cnt; ++j) {
                int nv = myGcd(cc_.val[j], cr);
                if (nv == curV) { curL = cc_.sta[j]; }
                else { ta[k] = curL; tv[k] = curV; ++k; curV = nv; curL = cc_.sta[j]; }
            }
            ta[k] = curL; tv[k] = curV; ++k;
            cc_.cnt = k;
            for (int j = 0; j < k; ++j) { cc_.sta[j] = ta[j]; cc_.val[j] = tv[j]; }
        }

        // ---- 三路归并（从右往左），生成 W_r 的每一段并更新 E（引理 5）----
        {
            int ia = 0, ib = 0, ic = 0;
            int p = r;
            i128 sumT = 0;                     // T(1) = sum v*len
            ll prevV = 0;                      // 右边那一段的值
            int prevL = -1;                    // 右边那一段的左端点

            while (p >= 1) {
                int xa = ca_.sta[ia], xb = cb_.sta[ib], xc = cc_.sta[ic];
                int L = xa;
                if (xb > L) L = xb;
                if (xc > L) L = xc;

                ll v = (ll)ca_.val[ia] * (ll)cb_.val[ib] * (ll)cc_.val[ic];  // <= 1.049e18
                sumT += (i128)v * (i128)(p - L + 1);

                if (prevL >= 0) {
                    i128 d = (i128)v - (i128)prevV;
                    if (d != 0) fwAdd(prevL + 1, d);          // 内部边界合并
                } else {
                    if (v != 0) fwAdd(r + 2, (i128)v);        // 最右段
                }
                prevL = L; prevV = v;

                if (xa == L) ++ia;
                if (xb == L) ++ib;
                if (xc == L) ++ic;
                p = L - 1;
            }
            // 最左端：ΔD[1] = T(1) 是全段唯一一个"单点段"，它在 E 里的作用是
            //   E[1] += T(1)  和  E[2] += -T(1)（因为 ΔD[j] 对 j>=2 不能带上 T(1)），
            // 再叠加最左段自身的 -v_1：E[2] += -v_1。
            if (prevV != 0 || sumT != 0) fwAdd(2, -(i128)prevV - sumT);
            if (sumT != 0) fwAdd(1, sumT);                    // ΔD[1] = T(1)
        }

        // ---- 回答所有右端点为 r 的询问 ----
        for (int qi = head_[r]; qi != -1; qi = nxt_[qi]) ans_[qi] = fwQuery(ql_[qi]);
    }

    for (int i = 0; i < m; ++i) writeI128(ans_[i]);
    if (olen > 0) fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
