// UOJ #246  标准 IO（附件只有 ex_routine*.in/out，无 .h/grader，题面无 quiz radio）
// 题意：max over 连续区间 [l,r], r-l+1>=k  的  s(l,r)*(r-l)，s = 区间内两两差的绝对值最小值。
// ===========================================================================
// 框架（与 uoj-246 / uoj-246b 同一套数学，正确性不变）：
//   f(s) = 「区间内任意两元素差 >= s」的最长区间长度。答案 = max{ s*(f(s)-1) : f(s)>=k }。
//   f 单调不增；且 (f(s)-1)*s <= m-1（值域 [1,m] 内两两 >= s 相距），故 s <= (m-1)/(k-1)。
//   枚举 s 用「最陡下降」跳步：已知 f(s)=c，则 s' in (s, ans/(c-1)] 必有
//   s'*(f(s')-1) <= s'*(c-1) <= ans，不可能改进，故下一个要试的 s = max(s+1, ans/(c-1)+1)。
//   只跳过「证得不可能更优」的 s ⇒ 不丢答案。
//
// ★ 本版换掉枚举框架的核心：把「每个 s 都从头 O(n log m) 求一遍 f」换成
//   **小/中 s 段用 O(n) 递推一次算一个 s**：
//     b_j(s) = max{ p<j : |a_p-a_j| < s }（值域窗口 (a_j-s, a_j+s) 的最大下标）
//     s→s+1 值域窗口只多两个端点值 a_j-s、a_j+s，故
//        b_j(s+1) = max( b_j(s), last_j[a_j-s], last_j[a_j+s] )
//     last_j[v] = max{p<j : a_p=v} 由同一趟扫描维护；同趟顺带算 M_j=max_{q<=j}b_q 与
//     f = max_j (j-M_j)。⇒ **一次 O(n) 扫描得到一个 s 的精确 f**（不是近似）。
//   递推态 b[] 可在任意 s 处由一趟值域线段树「重新播种」（顺带得到 f(s)），
//   于是「跳步」与「递推」可以交替：跳步跨过注定不优的 s 段，落在稠密阶梯段再递推。
//
// ★ 长平台处理：f(s)=c 且连续很多 s 不降时（如 [1,100000,199999] 重复），线性走会走 O(m) 步；
//   改用「指数探测 + 二分」求平台右端 e = max{s' : f(s')>=c}，候选 e*(c-1) 一次拿下。
//   触发条件：连续 24 个 s 的 f 不变（真有长平台才触发，密集阶梯段不会误触）。
//
// 逐次求值仍是三条等价精确通道（B 窗口回看 / A 值域扫描 / C 值域线段树），按代价选。
// ===========================================================================
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;

namespace {
int n, m, k;
std::vector<int> a;      // 1-indexed，值 1..m
std::vector<int> lastv;  // 值域「最后一次出现的下标」，带 PAD 前后缀（免边界判断 + 可预取）
std::vector<int> bv;     // b_j = max{p<j : |a_p-a_j| < s}
std::vector<int> seg;    // 值域线段树（叶子=该值上出现过的最大下标）
int P;                   // >= m 的 2 的幂
int PAD;                 // lastv 左右填充量
ll ans;

#ifdef STATS
long long g_eval, g_value, g_cap, g_seg, g_inc, g_seed, g_plateau;
#endif

// ---------------- 小/中 s：O(n) 递推，把 f(s) 从 s-1 推到 s ----------------
// 前置：bv[] 存的是 b_j(s-1)。返回精确 f(s)。
inline int fIncremental(int s) {
#ifdef STATS
    ++g_inc;
#endif
    const int d = s - 1;                       // 本次新纳入值域窗口的端点距离
    memset(lastv.data() + PAD, 0, sizeof(int) * (size_t)(m + 1));   // 只清核心区，填充区恒为 0
    int* lp = lastv.data() + PAD;
    const int* ap = a.data();
    int* bl = bv.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        if (j + 24 <= n) {                     // 预取 24 步之后的两个随机地址
            const int xf = ap[j + 24];
            __builtin_prefetch(lp + xf - d);
            __builtin_prefetch(lp + xf + d);
        }
        const int x = ap[j];
        int bj = bl[j];
        int w = lp[x - d]; if (w > bj) bj = w;
        w = lp[x + d];     if (w > bj) bj = w;
        bl[j] = bj;
        lp[x] = j;                             // 先查后写 => p<j
        if (bj > pref) pref = bj;
        const int len = j - pref;
        if (len > best) best = len;
    }
    return best;
}

// ---------------- 逐次求值：三条精确通道 ----------------
// B：窗口上限扫描。f(s) <= cap=(m-1)/s+1，只需回看 cap 个位置；从后往前第一个命中即 b_j。
int fCap(int s, int cap) {
#ifdef STATS
    ++g_cap;
#endif
    const int* ap = a.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        const int x = ap[j];
        int lo = j - cap; if (lo < 1) lo = 1;
        int b = lo - 1;
        int p = j - 1;
        for (; p - 7 >= lo; p -= 8) {          // 8 路：一次算 8 个，位掩码取「最后一个命中」
            const int c0 = ap[p] - x, c1 = ap[p - 1] - x, c2 = ap[p - 2] - x, c3 = ap[p - 3] - x;
            const int c4 = ap[p - 4] - x, c5 = ap[p - 5] - x, c6 = ap[p - 6] - x, c7 = ap[p - 7] - x;
            const unsigned mask =
                (unsigned)((c0 < 0 ? -c0 : c0) < s) | ((unsigned)((c1 < 0 ? -c1 : c1) < s) << 1) |
                ((unsigned)((c2 < 0 ? -c2 : c2) < s) << 2) | ((unsigned)((c3 < 0 ? -c3 : c3) < s) << 3) |
                ((unsigned)((c4 < 0 ? -c4 : c4) < s) << 4) | ((unsigned)((c5 < 0 ? -c5 : c5) < s) << 5) |
                ((unsigned)((c6 < 0 ? -c6 : c6) < s) << 6) | ((unsigned)((c7 < 0 ? -c7 : c7) < s) << 7);
            if (mask) { b = p - __builtin_ctz(mask); break; }
        }
        if (b == lo - 1) {
            for (; p >= lo; --p) {
                int d = ap[p] - x; if (d < 0) d = -d;
                if (d < s) { b = p; break; }
            }
        }
        if (b > pref) pref = b;
        const int len = j - pref;
        if (len > best) best = len;
    }
    if (best > cap) best = cap;
    return best;
}

// A：值域扫描，last[] 上连续区间 max（8 路展开、顺序访存）
int fValue(int s) {
#ifdef STATS
    ++g_value;
#endif
    memset(lastv.data() + PAD, 0, sizeof(int) * (size_t)(m + 1));
    int* lp = lastv.data() + PAD;
    const int* ap = a.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        const int v = ap[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = 0, t = L;
        for (; t + 7 <= R; t += 8) {
            const int w0 = lp[t], w1 = lp[t + 1], w2 = lp[t + 2], w3 = lp[t + 3];
            const int w4 = lp[t + 4], w5 = lp[t + 5], w6 = lp[t + 6], w7 = lp[t + 7];
            const int u0 = w0 > w1 ? w0 : w1, u1 = w2 > w3 ? w2 : w3;
            const int u2 = w4 > w5 ? w4 : w5, u3 = w6 > w7 ? w6 : w7;
            const int ua = u0 > u1 ? u0 : u1, ub = u2 > u3 ? u2 : u3;
            const int u = ua > ub ? ua : ub;
            if (u > b) b = u;
        }
        for (; t <= R; ++t) { int w = lp[t]; if (w > b) b = w; }
        if (b > pref) pref = b;
        const int len = j - pref;
        if (len > best) best = len;
        lp[v] = j;
    }
    return best;
}

// C：值域线段树（与 uoj-246.cpp 内核相同）
inline void pointUpd(int v, int val) {
    int i = v + P - 1;
    if (seg[i] >= val) return;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        const int l = seg[i << 1], r = seg[i << 1 | 1];
        const int nv = l > r ? l : r;
        if (seg[i] >= nv) break;
        seg[i] = nv;
    }
}
inline int rangeMax(int l, int r) {
    int res = 0;
    l += P - 1; r += P - 1;
    while (l <= r) {
        if (l & 1) { if (seg[l] > res) res = seg[l]; ++l; }
        if (!(r & 1)) { if (seg[r] > res) res = seg[r]; --r; }
        l >>= 1; r >>= 1;
    }
    return res;
}
// C 通道；fillB != 0 时顺带把 b_j(s) 写回 bv[]（用于重新播种递推态）
int fSeg(int s, bool fillB) {
#ifdef STATS
    ++g_seg;
#endif
    std::fill(seg.begin(), seg.end(), 0);
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        const int v = a[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = rangeMax(L, R);
        if (b > pref) pref = b;
        const int len = j - pref;
        if (len > best) best = len;
        if (fillB) bv[j] = b;
        pointUpd(v, j);
    }
    return best;
}

// 按预估代价选通道（三条都精确，选错不影响答案）
int evalLarge(int s) {
#ifdef STATS
    ++g_eval;
#endif
    int cap = (m - 1) / s + 1; if (cap > n) cap = n;
    const ll estV = 2LL * s;
    const ll estC = 3LL * cap / 2 + 2;
    const ll estS = 3LL * P;
    if (estC <= estS && estC <= estV) return fCap(s, cap);
    if (estV <= estS) return fValue(s);
    return fSeg(s, false);
}

// 在 s 处求 f(s) 并把递推态 bv[] 精确播种成 b_j(s)（供继续递推）
// 注意：fCap 的 b 只是「cap 内无冲突」的近似，不能用来播种（会让后续递推偏小），
// 所以播种只能用两条精确通道：值域扫描填 b，或线段树填 b。
int fValueFill(int s) {
#ifdef STATS
    ++g_value;
#endif
    memset(lastv.data() + PAD, 0, sizeof(int) * (size_t)(m + 1));
    int* lp = lastv.data() + PAD;
    const int* ap = a.data();
    int* bl = bv.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        const int v = ap[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = 0;
        for (int t = L; t <= R; ++t) { const int w = lp[t]; if (w > b) b = w; }
        bl[j] = b;
        if (b > pref) pref = b;
        const int len = j - pref;
        if (len > best) best = len;
        lp[v] = j;
    }
    return best;
}
int evalSeed(int s) {
#ifdef STATS
    ++g_seed;
#endif
    if (2LL * s <= 256) return fValueFill(s);
    return fSeg(s, true);
}


inline void consider(int s, int len) {
    if (len >= k) {
        const ll cand = (ll)s * (ll)(len - 1);
        if (cand > ans) ans = cand;
    }
}

// ---------------- 稀疏阶梯路径：b246 的分治枚举（原封不动） ----------------
// 对分治区间 [lo,hi]（已知 f(lo)）：ub = min(hi*(f(lo)-1), m-1)，ub<=ans 整段剪掉。
void solveDC(int lo, int hi, int fLo) {
    if (fLo < k) return;
    ll ub1 = (ll)hi * (ll)(fLo - 1);
    const ll ub2 = (ll)m - 1;
    const ll ub = ub1 < ub2 ? ub1 : ub2;
    if (ub <= ans) return;
    consider(lo, fLo);
    if (lo == hi) return;
    const int mid = lo + (hi - lo) / 2;
    if (mid == lo) { consider(hi, evalLarge(hi)); return; }
    const int fMid = evalLarge(mid);
    consider(mid, fMid);
    solveDC(lo, mid, fLo);
    if (fMid >= k) solveDC(mid, hi, fMid);
}

} // namespace

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 1;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 1;
    }
    ans = 0;
    int hiLim = m - 1;                       // s*(k-1) <= m-1
    if (k - 1 > 0) {
        const int q = (m - 1) / (k - 1);
        if (q < hiLim) hiLim = q;
    }
    if (hiLim <= 0) { printf("0\n"); return 0; }

    bool dense = false;
    // 递推段总扫描预算：n*S 次元素扫描 ~ 2.4e8；n 小时可整段扫完
    const ll budget = 240000000LL;
    int maxPass = (int)(budget / (ll)n);
    if (maxPass > 4096) maxPass = 4096;
    if (maxPass < 32) maxPass = 32;

    // 填充量必须覆盖任意一次递推的实际 s（s 最大到 hiLim），填充区只读不写、一次性清零
    PAD = hiLim + 2;
    lastv.assign((size_t)(m + 2 * PAD + 4), 0);
    bv.assign(n + 2, 0);
    P = 1;
    while (P < m) P <<= 1;
    seg.assign((size_t)P * 2, 0);

    // ---------------- 先探针：判断「中段阶梯是否贴住双曲线上界」 ----------------
    // 贴住 => 断点密集、逐次求值很贵 => 走递推路径；远离上界 => 分治剪枝很猛 => 走分治路径。
    // 探针只用 2 次便宜求值，判错只影响速度、不影响正确性（两条路径都精确）。
    {
        int sq = 1; while ((ll)(sq + 1) * (sq + 1) <= (ll)m) ++sq;      // floor(sqrt(m))
        int p1 = sq; if (p1 > hiLim) p1 = hiLim;
        int p2 = 2 * sq; if (p2 > hiLim) p2 = hiLim;
        int f1 = evalLarge(p1);
        int f2 = (p2 != p1) ? evalLarge(p2) : f1;
        consider(p1, f1);
        if (p2 != p1) consider(p2, f2);
        ll cap1 = (ll)(m - 1) / p1 + 1;
        // f(p1) 达到 cap 的 40% 以上 => 判为密集阶梯
        dense = (f1 >= k) && ((ll)f1 * 10 >= cap1 * 3);
    }

    if (dense) {
        // ================= 路径 A：O(n) 递推 + 最陡下降 + 长平台二分 =================
        int s = 0, c = 0, passes = 0, prevF = -1, eqRun = 0;
        ++s; ++passes;
        c = fIncremental(s);
        while (true) {
            if (c < k) break;
            consider(s, c);
            if (ans >= (ll)m - 1) break;
            int nxt = (int)(ans / (ll)(c - 1)) + 1;
            if (nxt <= s) nxt = s + 1;
            if (nxt > hiLim) break;
            const int gap = nxt - s;
            if (passes >= maxPass) {
                s = nxt;
                c = evalLarge(s);
                prevF = -1; eqRun = 0;
                continue;
            }
            if (gap <= 32) { ++s; ++passes; c = fIncremental(s); }
            else { s = nxt; c = evalSeed(s); passes = 0; prevF = -1; eqRun = 0; }
            if (c < k) continue;
            if (c == prevF) {
                if (++eqRun >= 24) {
#ifdef STATS
                    ++g_plateau;
#endif
                    int e = s, badPos = -1;
                    for (ll off = 1; ; off <<= 1) {
                        const ll p = (ll)s + off;
                        if (p > hiLim) { badPos = -1; break; }
                        const int v = evalLarge((int)p);
                        if (v >= c) e = (int)p;
                        else { badPos = (int)p; break; }
                    }
                    if (badPos < 0) {
                        int lo = e, hi = hiLim;
                        while (lo < hi) {
                            const int mid = lo + (hi - lo + 1) / 2;
                            if (evalLarge(mid) >= c) lo = mid; else hi = mid - 1;
                        }
                        e = lo;
                    } else {
                        while (e + 1 < badPos) {
                            const int mid = e + (badPos - e) / 2;
                            const int v = evalLarge(mid);
                            if (v >= c) e = mid; else badPos = mid;
                        }
                    }
                    consider(e, c);
                    if (e >= hiLim) { s = e; break; }
                    s = e + 1;
                    c = evalSeed(s);
                    passes = 0; prevF = -1; eqRun = 0;
                    continue;
                }
            } else eqRun = 0;
            prevF = c;
        }
    } else {
        // ================= 路径 B：几何阶梯下界 + 分治枚举（b246 原框架） =================
        for (int t = 1; t <= hiLim; ) {
            const int f = evalLarge(t);
            if (f < k) break;
            consider(t, f);
            if (ans >= (ll)m - 1) break;
            if (t > hiLim / 2) break;
            t <<= 1;
        }
        if (ans < (ll)m - 1) {
            const int f1 = evalLarge(1);
            if (f1 >= k) {
                consider(1, f1);
                solveDC(1, hiLim, f1);
            }
        }
    }

    printf("%lld\n", ans);
#ifdef STATS
    fprintf(stderr, "path=%s evals=%lld (value=%lld cap=%lld seg=%lld) inc=%lld seed=%lld plateau=%lld ans=%lld\n",
            dense ? "inc" : "dc", g_eval, g_value, g_cap, g_seg, g_inc, g_seed, g_plateau, ans);
#endif
    return 0;
}
