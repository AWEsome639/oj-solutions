/* UOJ #1094 【UNR #10】麦田 —— O(n + q) 版本
 *
 * 题意：给长度 n 的序列 a，每次查询 [l,r]，把子串当独立序列，反复把所有
 *       严格局部极小 (1<i<m) 同时置为 max(邻居)，到稳定，求稳定后元素和。
 *
 * 关键结论（本文件实现的算法）：
 *  记 RU(i) = 从 i 出发的最大严格递增段右端（a[i]<a[i+1]<...<a[RU(i)]），
 *     DL(i) = 终止于 i 的最大严格递减段左端（a[DL(i)]>...>a[i]）。
 *  一次查询 [l,r]，令 L=min(RU(l),r)，D=max(DL(r),l)（裁剪到查询内）：
 *   · 若 L >= D-1：整段是一条严格"山形"（先升后降、含平顶边界情形），
 *     无严格局部极小 ⇒ 一格不动，答案 = Σa[l..r]。
 *   · 否则答案 = Σa[l..L] + ΣF[L+1..D-1] + Σa[D..r]，
 *     其中 F = 整个数组（不带墙）跑完稳定后的数组，预处理 O(n) 得到。
 *
 *  为什么：查询与全体数组只可能在"被墙截断的波"上不同。波只能沿严格递增
 *  段推进（格 i 上升需 a[i+1]>a[i] 且左邻已更高），且每格至多上升一次、
 *  上升后永久冻结；而 l 是墙 ⇒ 段 [l,L] 内每格的左邻恒小于它，归纳可知
 *  该段内谁也不升（F 同段则被外侧的波抬高）。故差异只落在两端各自的
 *  "单调段"上，中段 [L+1,D-1] 与全体数组完全同步。三条前缀和即可 O(1) 回答。
 *
 * 复杂度：预处理 O(n)（全体数组一轮一轮推进，每格至多上升一次），
 *         单次查询 O(1)，总 O(n + q)，空间 O(n)。
 */
#include <cstdio>
#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <vector>
#include <algorithm>

namespace FastIO {
    static const int S = 1 << 22;
    static char ibuf[S], obuf[S];
    static int ipos = 0, ilen = 0, opos = 0;
    inline char gc() {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, S, stdin);
            ipos = 0;
            if (ilen == 0) return EOF;
        }
        return ibuf[ipos++];
    }
    template <typename T>
    inline bool read(T &x) {
        char c; T sign = 1; x = 0;
        c = gc();
        if (c == EOF) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = gc();
            if (c == EOF) return false;
        }
        if (c == '-') { sign = -1; c = gc(); }
        while (c >= '0' && c <= '9') { x = x * 10 + (T)(c - '0'); c = gc(); }
        x *= sign;
        return true;
    }
    inline void pc(char c) {
        if (opos == S) { fwrite(obuf, 1, opos, stdout); opos = 0; }
        obuf[opos++] = c;
    }
    template <typename T>
    inline void write(T x) {
        if (x == 0) { pc('0'); return; }
        if (x < 0) { pc('-'); x = -x; }
        char s[30]; int cnt = 0;
        while (x > 0) { s[cnt++] = char('0' + (int)(x % 10)); x /= 10; }
        while (cnt--) pc(s[cnt]);
    }
    template <typename T>
    inline void writeln(T x) { write(x); pc('\n'); }
    inline void flush() { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

static const int MAXN = 1000005;
static int a[MAXN];      /* 原数组 */
static int F[MAXN];      /* 全体数组稳定后的值 */
static int RU[MAXN];     /* 严格递增段右端 */
static int DL[MAXN];     /* 严格递减段左端 */
static int markArr[MAXN];
static int64_t PA[MAXN]; /* a 的前缀和 */
static int64_t PF[MAXN]; /* F 的前缀和 */

/* 把 v[0..m-1] 就地推进到稳定态（每格至多上升一次，总 O(m)） */
static void stabilize(int *v, int m, int *mark, std::vector<int> &cur, std::vector<int> &nxt) {
    if (m <= 2) return;
    int stamp = 0;
    cur.clear(); nxt.clear();
    ++stamp;
    for (int i = 1; i + 1 < m; ++i) {
        if (v[i - 1] > v[i] && v[i + 1] > v[i]) {
            cur.push_back(i);
            mark[i] = stamp;
        }
    }
    while (!cur.empty()) {
        for (size_t k = 0; k < cur.size(); ++k) {          /* 同轮用旧值同时写回；
                                                              同轮上升格互不相邻 ⇒ 顺序写等价 */
            int i = cur[k];
            int w = v[i - 1] > v[i + 1] ? v[i - 1] : v[i + 1];
            v[i] = w;
        }
        ++stamp;
        nxt.clear();
        for (size_t k = 0; k < cur.size(); ++k) {
            int i = cur[k];
            for (int d = -1; d <= 1; d += 2) {
                int j = i + d;
                if (j < 1 || j + 1 >= m) continue;
                if (mark[j] == stamp) continue;
                if (v[j - 1] > v[j] && v[j + 1] > v[j]) {
                    mark[j] = stamp;
                    nxt.push_back(j);
                }
            }
        }
        cur.swap(nxt);
    }
}

int main() {
    int n, q;
    if (!FastIO::read(n)) return 0;
    FastIO::read(q);
    for (int i = 0; i < n; ++i) FastIO::read(a[i]);

    /* ---- 预处理 ---- */
    /* 严格递增段右端 */
    RU[n - 1] = n - 1;
    for (int i = n - 2; i >= 0; --i) RU[i] = (a[i] < a[i + 1]) ? RU[i + 1] : i;
    /* 严格递减段左端 */
    DL[0] = 0;
    for (int i = 1; i < n; ++i) DL[i] = (a[i - 1] > a[i]) ? DL[i - 1] : i;

    /* 全体数组的稳定态 F（本轮 BFS，每格至多上升一次） */
    for (int i = 0; i < n; ++i) F[i] = a[i];
    {
        std::vector<int> cur, nxt;
        cur.reserve((size_t)(n / 2 + 2));
        nxt.reserve((size_t)(n / 2 + 2));
        stabilize(F, n, markArr, cur, nxt);
    }

    PA[0] = 0;
    PF[0] = 0;
    for (int i = 0; i < n; ++i) {
        PA[i + 1] = PA[i] + (int64_t)a[i];
        PF[i + 1] = PF[i] + (int64_t)F[i];
    }

    /* ---- 查询：O(1) ---- */
    for (int qi = 0; qi < q; ++qi) {
        int l, r;
        FastIO::read(l); FastIO::read(r);
        --l; --r;                                   /* 0-indexed, inclusive */
        int L = RU[l]; if (L > r) L = r;             /* 左侧递增段（裁到查询内） */
        int D = DL[r]; if (D < l) D = l;             /* 右侧递减段（裁到查询内） */
        int64_t ans;
        if (L >= D - 1) {
            /* 整段山形，无严格局部极小：一格不动 */
            ans = PA[r + 1] - PA[l];
        } else {
            /* 左递增段保持原值 + 中段与全体数组同步 + 右递减段保持原值 */
            ans = (PA[L + 1] - PA[l]) + (PF[D] - PF[L + 1]) + (PA[r + 1] - PA[D]);
        }
        FastIO::writeln(ans);
    }

    FastIO::flush();
    return 0;
}
