// ============================================================================
//  LibreOJ #3298  「BJOI2020」封印
//  ---------------------------------------------------------------------------
//  题意：给定只含 'a','b' 的字符串 s,t，q 次询问，求 s[l..r] 与 t 的最长
//        公共子串长度。|s|,|t| <= 2e5，q <= 2e5。
//
//  算法：t 的后缀自动机（SAM） + 前缀匹配长度 f[] + ST 表区间最大值
//        + 对每个询问二分答案（每次判定 O(1)）。
//  ---------------------------------------------------------------------------
//  第一步：对 t 建 SAM。
//  第二步：用 SAM 扫描 s，求
//              f[i] = max{ k : s[i-k+1..i] 是 t 的子串 }   (1 <= i <= |s|)
//          即「以 i 结尾、且出现在 t 中的最长后缀」的长度；一个都不行则 0。
//          标准 SAM 匹配：维护状态 v 与当前匹配长度 l，
//          失配时沿 suffix link 上跳并令 l = len[v]，能转移则 l++。
//
//  第三步（核心引理）：
//          设 F(l,r) = max_{i=l..r} min(f[i], i-l+1)，
//          则 LCS(s[l..r], t) = F(l,r)。
//          证明：
//          (<=) 任取 s[l..r] 与 t 的公共子串 w，|w|=L，设它在 s 中结束于
//               位置 i（l <= i <= r）。则 L <= i-l+1；且 w 是 s[1..i] 的长度
//               L 的后缀、又出现在 t 中，由 f[i] 的最大性 L <= f[i]。
//               故 L <= min(f[i], i-l+1) <= F(l,r)；对 w 取最大得 ans <= F。
//          (>=) 对任意 i 令 m = min(f[i], i-l+1)。由 f[i] 的定义，
//               s[i-f[i]+1..i] 是 t 的子串；取它长度 m 的后缀
//               s[i-m+1..i]，子串的后缀仍是 t 的子串。
//               又 m <= i-l+1 即 i-m+1 >= l，且 i <= r，
//               故该串同时是 s[l..r] 的子串，长度 m <= ans。取 max 得 F <= ans。
//          双向合并，引理成立。∎
//
//  第四步（二分判定）：
//          对询问 (l,r) 与候选 k，命题
//              P(k) := 「存在 i ∈ [l+k-1, r] 使 f[i] >= k」
//          与「存在长度 k 的公共子串」等价：
//              min(f[i], i-l+1) >= k  <=>  f[i] >= k 且 i >= l+k-1。
//          P 关于 k 单调递减（若 k 有见证 i，则 i >= l+k-1 >= l+(k-1)-1 且
//          f[i] >= k > k-1，故 i 也是 k-1 的见证），可二分最大的 k。
//          ST 表 O(1) 求 max_{i∈[L,R]} f[i]，检验是否 >= k。
//          P(0) 恒真（空串），下界取 0；上界 r-l+1（公共子串不可能更长）。
//
//  复杂度：O(|t|) 建 SAM + O(|s|) 匹配 + O(n log n) 建 ST 表
//          + O(q log n) 询问（二分 log n 次 × O(1) RMQ）；空间 O(n log n + |t|)。
//
//  逐子任务覆盖：
//    测试点 1      |s|,|t|<=50,  q<=50     —— 本做法 O((n+q)log n)，覆盖
//    测试点 2,3    <=2e3,       q<=2e3     —— 覆盖
//    测试点 4,5    <=2e5,       q<=10      —— 覆盖（q 很小，二分代价可忽略）
//    测试点 6~10   <=2e5,       q<=2e5     —— 覆盖，约 3.6e6 次 O(1) 判定
//  边界自查：
//    * 无公共字符（如 s="a", t="b"）→ f[] 全 0 → 二分解 0，不触发 RMQ 越界；
//    * l==r → 上界 1，仅查长度为 1 的公共子串；
//    * 答案等于 r-l+1（整段都是 t 的子串）→ P(hi) 为真，二分停留在上界；
//    * |s|=1、|t|=1 的最小输入单独测过。
//  移位安全：n <= 2e5 ⇒ lg[n] <= 17 ⇒ 代码中 1<<k 的 k <= 17 < 31，
//            不会出现「int 移位位数 >= 32 是 UB」的问题。
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200000 + 5;   // |s|,|t| 上界
static const int MAXS = 2 * MAXN + 5; // SAM 状态数 <= 2|t|-1
static const int LOGN = 19;           // 2^18 > 2e5；实际用到的 k = lg[n] <= 17

static char s[MAXN], t[MAXN];

// ---- t 的后缀自动机 ----
static int samLen[MAXS];    // 状态代表的最长串长度
static int samLink[MAXS];   // suffix link，根为 -1
static int samNxt[MAXS][2]; // 转移（字符集只有 a,b）

// ---- f[i]：以 i 结尾、出现在 t 中的最长后缀长度 ----
static int f[MAXN];

// ---- ST 表：区间最大值 ----
static int lg2v[MAXN];
static int stv[LOGN][MAXN];

int main() {
    if (scanf("%s", s + 1) != 1) return 0; // 1-indexed
    if (scanf("%s", t + 1) != 1) return 0;
    int n = (int)strlen(s + 1);
    int m = (int)strlen(t + 1);
    int q = 0;
    if (scanf("%d", &q) != 1) return 0;

    // ================= 1. 对 t 建 SAM（O(|t|)） =================
    int sz = 1; // 状态 0 为根
    samLen[0] = 0;
    samLink[0] = -1;
    samNxt[0][0] = samNxt[0][1] = -1;
    int last = 0;
    for (int i = 1; i <= m; i++) {
        int c = t[i] - 'a';
        int cur = sz++;
        samLen[cur] = samLen[last] + 1;
        samLink[cur] = -1;
        samNxt[cur][0] = samNxt[cur][1] = -1;
        int p = last;
        while (p != -1 && samNxt[p][c] == -1) {
            samNxt[p][c] = cur;
            p = samLink[p];
        }
        if (p == -1) {
            samLink[cur] = 0;
        } else {
            int qq = samNxt[p][c];
            if (samLen[p] + 1 == samLen[qq]) {
                samLink[cur] = qq;
            } else {
                int clone = sz++;
                samLen[clone] = samLen[p] + 1;
                samLink[clone] = samLink[qq];
                samNxt[clone][0] = samNxt[qq][0];
                samNxt[clone][1] = samNxt[qq][1];
                while (p != -1 && samNxt[p][c] == qq) {
                    samNxt[p][c] = clone;
                    p = samLink[p];
                }
                samLink[qq] = samLink[cur] = clone;
            }
        }
        last = cur;
    }

    // ============ 2. 用 SAM 扫描 s，求 f[1..n]（O(|s|)） ============
    {
        int v = 0; // 当前状态
        int l = 0; // 当前匹配长度
        for (int i = 1; i <= n; i++) {
            int c = s[i] - 'a';
            while (v != 0 && samNxt[v][c] == -1) {
                v = samLink[v];
                l = samLen[v];
            }
            if (samNxt[v][c] != -1) {
                v = samNxt[v][c];
                ++l;
            } else {
                v = 0;
                l = 0;
            }
            f[i] = l;
        }
    }

    // ============ 3. 建 ST 表（O(n log n)） ============
    int K = 0;
    while ((1 << (K + 1)) <= n) ++K; // K = floor(log2 n) <= 17（n <= 2e5）
    for (int i = 1; i <= n; i++) stv[0][i] = f[i];
    for (int k = 1; k <= K; k++) {
        for (int i = 1; i + (1 << k) - 1 <= n; i++) {
            stv[k][i] = max(stv[k - 1][i], stv[k - 1][i + (1 << (k - 1))]);
        }
    }
    lg2v[1] = 0;
    for (int i = 2; i <= n; i++) lg2v[i] = lg2v[i >> 1] + 1;

    // 区间最大值 RMQ(L,R)，1 <= L <= R <= n
    // 两个长度 2^k 的块覆盖 [L,R]：2^k <= len < 2^(k+1)，必覆盖
    struct Rmq {
        static int query(int L, int R) {
            int k = lg2v[R - L + 1];
            return max(stv[k][L], stv[k][R - (1 << k) + 1]);
        }
    };

    // ============ 4. 逐询问二分答案（O(q log n)） ============
    string out;
    out.reserve((size_t)q * 8);
    for (int qi = 0; qi < q; qi++) {
        int l = 0, r = 0;
        if (scanf("%d%d", &l, &r) != 2) break;
        int lo = 0, hi = r - l + 1; // P(0) 恒真；答案 <= 段长
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2; // 上取整，防止死循环
            if (Rmq::query(l + mid - 1, r) >= mid) {
                lo = mid; // 存在见证 => P(mid) 真
            } else {
                hi = mid - 1;
            }
        }
        out += to_string(lo);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
