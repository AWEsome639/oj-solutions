// UOJ #395  【NOI2018】你的名字
// 形态依据: 附件只有 ex_name1/2.in/ans, 没有 xxx.h + grader.cpp => 标准 IO, 必须有 main
//
// ans(T,l,r) = #distinct(T) - #(T 的不同子串中出现在 S[l..r] 里的个数)
//
// 1) 建 S 的 SAM; link 树做 DFS 得到 tin/sz, 于是 endpos(v) = {前缀终点 last_p : p 在 v 的子树内}
// 2) 离线: 询问按 r 排序. r 从 1 增到 |S| 时把 p=r 激活到位置 tin[last_r] 上(值= r).
//    这样 "∃ p ∈ endpos(q), l+L <= p <= r" == 子树区间最大值 >= l+L. 上一棵区间最大值线段树即可.
// 3) 沿 S 的 SAM 匹配 T, 带上述限制求 lim[i] = T[1..i] 的、出现在 S[l..r] 中的最长后缀长度;
//    扩展失败时长度逐位回退(落到 link 状态), 均摊 O(|T|).
// 4) 建 T 的 SAM, 把 lim 挂到前缀终点状态, 沿 link 上推 h[link]=max(h[link],min(h[v],len[link])),
//    答案 = sum_v max(0, len[v] - max(len[link[v]], h[v]))
//
// 显式包含用到的每个类型:
//   FILE/getchar/putchar  <cstdio>
//   memcpy/memset         <cstring>
//   getenv                <cstdlib>
//   assert                <cassert>
//   size_t                <cstddef>
//   std::max/std::min     <algorithm>
//   std::string           <string>
//   std::vector           <vector>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cassert>
#include <cstddef>
#include <algorithm>
#include <string>
#include <vector>

static const int MAXSN = 500005;   // |S| <= 5e5
static const int MAXSS = 1000005;  // S 的 SAM 状态数 (<= 2|S|)
static const int MAXTS = 1000005;  // T 的 SAM 状态数 (|T| <= 5e5)

static int sNxt[MAXSS][26];
static int sLink[MAXSS], sLen[MAXSS];
static int sTin[MAXSS], sSz2[MAXSS];
static int eHead[MAXSS], eNxt[MAXSS];
static int stk[MAXSS];

static int tNxt[MAXTS][26];
static int tLink[MAXTS], tLen[MAXTS];
static int tLastPos[MAXSN];
static int h[MAXTS];
static int tCnt[MAXSN];
static int sCnt[MAXSN];
static int ord[MAXSS];
static int lim[MAXSN];

// 前缀终点状态 (1-indexed 位置)
static int preState[MAXSN];
// 区间最大值线段树 (域 = tin, 大小 = S 的 SAM 状态数)
static int segN;
static int *seg;

// -------------- 快速读入 / 输出 --------------
static inline int rdInt(void) {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9')) c = getchar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
static void rdStr(std::string &s) {
    int c = getchar();
    while (c != EOF && (c < 'a' || c > 'z')) c = getchar();
    s.clear();
    while (c >= 'a' && c <= 'z') { s.push_back((char)c); c = getchar(); }
}
static char obuf[1 << 22];
static int olen;
static void outLL(long long x) {
    char tmp[24]; int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x > 0) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) obuf[olen++] = tmp[--k];
    obuf[olen++] = '\n';
}

// -------------- S 的 SAM --------------
static int sSz, sLast;
static void extendS(int c) {
    int cur = ++sSz;
    sLen[cur] = sLen[sLast] + 1;
    memset(sNxt[cur], 0, sizeof(sNxt[cur]));
    int p = sLast;
    while (p && !sNxt[p][c]) { sNxt[p][c] = cur; p = sLink[p]; }
    if (!p) sLink[cur] = 1;
    else {
        int q = sNxt[p][c];
        if (sLen[q] == sLen[p] + 1) sLink[cur] = q;
        else {
            int cl = ++sSz;
            sLen[cl] = sLen[p] + 1;
            memcpy(sNxt[cl], sNxt[q], sizeof(sNxt[q]));
            sLink[cl] = sLink[q];
            while (p && sNxt[p][c] == q) { sNxt[p][c] = cl; p = sLink[p]; }
            sLink[q] = cl; sLink[cur] = cl;
        }
    }
    sLast = cur;
}

// -------------- T 的 SAM (每询问重建) --------------
static int tSz, tLast;
static void extendT(int c) {
    int cur = ++tSz;
    tLen[cur] = tLen[tLast] + 1;
    h[cur] = 0;
    memset(tNxt[cur], 0, sizeof(tNxt[cur]));
    int p = tLast;
    while (p && !tNxt[p][c]) { tNxt[p][c] = cur; p = tLink[p]; }
    if (!p) tLink[cur] = 1;
    else {
        int q = tNxt[p][c];
        if (tLen[q] == tLen[p] + 1) tLink[cur] = q;
        else {
            int cl = ++tSz;
            tLen[cl] = tLen[p] + 1;
            h[cl] = 0;
            memcpy(tNxt[cl], tNxt[q], sizeof(tNxt[q]));
            tLink[cl] = tLink[q];
            while (p && tNxt[p][c] == q) { tNxt[p][c] = cl; p = tLink[p]; }
            tLink[q] = cl; tLink[cur] = cl;
        }
    }
    tLast = cur;
}

// -------------- 区间最大值线段树 --------------
static void segInit(int size) {          // 域 = 1..size
    segN = 1;
    while (segN < size) segN <<= 1;
    seg = (int *)calloc((size_t)(segN * 2 + 2), sizeof(int));
    assert(seg != NULL);
}
static void segSet(int pos, int val) {
    int i = pos + segN - 1;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        int a = seg[i << 1], b = seg[i << 1 | 1];
        seg[i] = a > b ? a : b;
    }
}
static int segQ(int ql, int qr) {        // [ql, qr]
    if (ql > qr) return 0;
    int res = 0;
    int l = ql + segN - 1, r = qr + segN - 1;
    while (l <= r) {
        if (l & 1) { if (seg[l] > res) res = seg[l]; ++l; }
        if (!(r & 1)) { if (seg[r] > res) res = seg[r]; --r; }
        l >>= 1; r >>= 1;
    }
    return res;
}

int main(void) {
    std::string S, T;
    rdStr(S);
    int n = (int)S.size();
    assert(n >= 1 && n <= 500000);                 // 题面: 1 <= |S| <= 5e5

    // ---- 建 S 的 SAM, 记录每个前缀的终点状态 ----
    sSz = 1; sLast = 1; sLen[1] = 0; sLink[1] = 0;
    memset(sNxt[1], 0, sizeof(sNxt[1]));
    for (int i = 1; i <= n; ++i) {
        extendS(S[i - 1] - 'a');
        preState[i] = sLast;
    }

    // ---- link 树 (CSR 链), 计数排序求 len 序 ----
    memset(eHead, 0, (size_t)(sSz + 1) * sizeof(int));
    for (int v = 2; v <= sSz; ++v) { eNxt[v] = eHead[sLink[v]]; eHead[sLink[v]] = v; }

    // ---- DFS 求 tin / 子树大小 ----
    int timer = 0, top = 0;
    stk[top++] = 1;
    while (top) {
        int v = stk[--top];
        sTin[v] = ++timer;
        for (int u = eHead[v]; u; u = eNxt[u]) stk[top++] = u;
    }
    assert(timer == sSz);                          // 所有状态都可达
    for (int v = 1; v <= sSz; ++v) sSz2[v] = 1;
    // 按 len 降序累加子树大小 (link 的 len 更小)
    memset(sCnt, 0, (size_t)(n + 1) * sizeof(int));
    for (int v = 1; v <= sSz; ++v) ++sCnt[sLen[v]];
    for (int i = 1; i <= n; ++i) sCnt[i] += sCnt[i - 1];
    for (int v = sSz; v >= 1; --v) ord[sCnt[sLen[v]]--] = v;
    for (int i = sSz; i >= 2; --i) { int v = ord[i]; sSz2[sLink[v]] += sSz2[v]; }
    assert(sSz2[1] == sSz);

    // ---- 读入全部询问 (离线按 r 处理) ----
    int Q = rdInt();
    assert(Q >= 1 && Q <= 100000);                 // 题面: Q <= 1e5
    std::vector<int> qOff((size_t)Q + 1, 0), qL((size_t)Q), qR((size_t)Q);
    std::vector<int> qHead((size_t)n + 1, -1), qNext((size_t)Q, -1);
    std::vector<char> tbuf;
    long long sumT = 0;
    for (int qi = 0; qi < Q; ++qi) {
        rdStr(T);
        int l = rdInt(), r = rdInt();
        assert((int)T.size() >= 1 && (int)T.size() <= 500000);  // 1 <= |T| <= 5e5
        assert(1 <= l && l <= r && r <= n);                     // 1 <= l <= r <= |S|
        sumT += (long long)T.size();
        assert(sumT <= 1000000);                                // sum|T| <= 1e6
        qOff[qi] = (int)tbuf.size();
        tbuf.insert(tbuf.end(), T.begin(), T.end());
        qL[qi] = l; qR[qi] = r;
        qNext[qi] = qHead[r]; qHead[r] = qi;           // 按 r 挂链
    }
    qOff[Q] = (int)tbuf.size();
    assert((long long)tbuf.size() == sumT);

    // ---- 线段树 (域 = tin, 值 = 已激活的最大位置) ----
    segInit(sSz);

    // ---- 按 r 递增激活, 处理该 r 上的所有询问 ----
    std::vector<long long> ansv((size_t)Q, 0);
    for (int r = 1; r <= n; ++r) {
        segSet(sTin[preState[r]], r);                  // endpos 集合里加入 r
        for (int qi = qHead[r]; qi != -1; qi = qNext[qi]) {
            const char *tp = tbuf.data() + qOff[qi];
            int m = qOff[qi + 1] - qOff[qi];
            int l = qL[qi];
            assert(m >= 1 && 1 <= l && l <= r && r <= n);

            // ---- 1. 带区间限制的匹配 ----
            int p = 1, L = 0;
            for (int i = 0; i < m; ++i) {
                int c = tp[i] - 'a';
                while (1) {
                    if (L == 0) {                      // p 必为根
                        int q = sNxt[p][c];
                        if (q && segQ(sTin[q], sTin[q] + sSz2[q] - 1) >= l) { p = q; L = 1; }
                        break;
                    }
                    int q = sNxt[p][c];
                    if (q && segQ(sTin[q], sTin[q] + sSz2[q] - 1) >= l + L) { p = q; ++L; break; }
                    --L;                               // 回退一位
                    if (L == sLen[sLink[p]]) p = sLink[p];
                }
                lim[i] = L;
            }

            // ---- 2. 建 T 的 SAM ----
            tSz = 1; tLast = 1; tLen[1] = 0; tLink[1] = 0; h[1] = 0;
            memset(tNxt[1], 0, sizeof(tNxt[1]));
            for (int i = 0; i < m; ++i) {
                extendT(tp[i] - 'a');
                tLastPos[i] = tLast;
            }
            for (int i = 0; i < m; ++i) {
                int v = tLastPos[i];
                if (lim[i] > h[v]) h[v] = lim[i];
            }
            memset(tCnt, 0, (size_t)(m + 1) * sizeof(int));
            for (int v = 1; v <= tSz; ++v) ++tCnt[tLen[v]];
            for (int i = 1; i <= m; ++i) tCnt[i] += tCnt[i - 1];
            for (int v = tSz; v >= 1; --v) ord[tCnt[tLen[v]]--] = v;
            for (int i = tSz; i >= 2; --i) {
                int v = ord[i];
                int nv = h[v] < tLen[tLink[v]] ? h[v] : tLen[tLink[v]];
                if (nv > h[tLink[v]]) h[tLink[v]] = nv;
            }
            // ---- 3. 统计 (状态 v 覆盖长度 (len[link[v]], len[v]], 实际最长只到 h[v]) ----
            long long res = 0;
            for (int v = 2; v <= tSz; ++v) {
                int low = tLen[tLink[v]] > h[v] ? tLen[tLink[v]] : h[v];
                if (tLen[v] > low) res += (long long)tLen[v] - low;
            }
            ansv[qi] = res;
        }
    }
    for (int qi = 0; qi < Q; ++qi) outLL(ansv[qi]);
    if (olen) fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
