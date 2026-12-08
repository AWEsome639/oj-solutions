// UOJ #46 【清华集训2014】玄学
// "附件只有样例、无 .h/grader.cpp" => 标准 IO、必须有 main()
// 做法：以“计划编号”为叶子建线段树；每个结点存“位置 -> 复合变换(a,b)”的分段常值函数。
//   叶子: 该计划在 [l,r] 上取 (a,b)，其余位置取恒等 (1,0)。
//   合并: 右子 ∘ 左子，逐段双指针扫，得到段数 = 两子段数之和量级。
// 在线插入：线段树静态开满(2^17)，结点仅在“子树所有叶子都已出现”时合并一次 => 总复杂度 O(M log M)。
// 查询 [l,r] 分解成 O(log) 个已建成结点，每个结点内二分位置 k 取 (a,b)，依次复合。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

// ---------- fast input ----------
static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
static inline int gc_() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline int rd() {
    int c = gc_();
    while (c != -1 && (c < '0' || c > '9')) c = gc_();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc_(); }
    return x;
}

static int N, MOD;                 // n, m
static const int SZ = 1 << 17;     // >= 100000 个修改的上界

// 分段函数池：每个结点一段连续区间 [off, off+len)
static std::vector<int> LO, PA, PB;
static std::vector<int> NOFF, NLEN;
static std::vector<char> BUILT;
static int curStart = 0;

static inline void pushPiece(int lo, int a, int b) {
    if ((int)LO.size() > curStart && PA.back() == a && PB.back() == b) return; // 相邻同变换合并
    LO.push_back(lo); PA.push_back(a); PB.push_back(b);
}

// 建叶子：单个计划 (L,R,a,b)
static void buildLeaf(int v, int L, int R, int a, int b) {
    curStart = (int)LO.size();
    if (L > 1) pushPiece(1, 1, 0);
    pushPiece(L, a, b);
    if (R < N) pushPiece(R + 1, 1, 0);
    NOFF[v] = curStart;
    NLEN[v] = (int)LO.size() - curStart;
    BUILT[v] = 1;
}

// 合并：右子 ∘ 左子
static void buildNode(int v, int lc, int rc) {
    curStart = (int)LO.size();
    int oL = NOFF[lc], nL = NLEN[lc], oR = NOFF[rc], nR = NLEN[rc];
    int i = 0, j = 0, pos = 1;
    const long long md = MOD;
    while (pos <= N) {
        int hiL = (i + 1 < nL) ? LO[oL + i + 1] - 1 : N;
        int hiR = (j + 1 < nR) ? LO[oR + j + 1] - 1 : N;
        int hi = hiL < hiR ? hiL : hiR;
        long long al = PA[oL + i], bl = PB[oL + i];
        long long ar = PA[oR + j], br = PB[oR + j];
        int A = (int)(ar * al % md);
        int B = (int)((ar * bl + br) % md);
        pushPiece(pos, A, B);
        pos = hi + 1;
        if (hi == hiL) ++i;
        if (hi == hiR) ++j;
    }
    NOFF[v] = curStart;
    NLEN[v] = (int)LO.size() - curStart;
    BUILT[v] = 1;
}

static int qnodes[80];

// 把位置 k 上的 (a,b) 复合进 val
static inline long long applyNode(int v, int k, long long val) {
    int s = NOFF[v], len = NLEN[v];
    int lo = s, hi = s + len - 1, ans = s;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (LO[mid] <= k) { ans = mid; lo = mid + 1; } else hi = mid - 1;
    }
    return ((long long)PA[ans] * val + PB[ans]) % MOD;
}

int main() {
    int feature = rd();
    if (feature < 0) return 0;
    bool enc = (feature & 1) != 0;
    N = rd(); MOD = rd();
    std::vector<int> init(N + 1);
    for (int i = 1; i <= N; ++i) init[i] = rd();
    int q = rd();

    NOFF.assign(2 * SZ, 0); NLEN.assign(2 * SZ, 0); BUILT.assign(2 * SZ, 0);
    LO.reserve(1 << 22); PA.reserve(1 << 22); PB.reserve(1 << 22);

    int lastans = 0, mcnt = 0;
    static char obuf[1 << 22];
    size_t olen = 0;

    for (int qi = 0; qi < q; ++qi) {
        int cmd = rd();
        if (cmd == 1) {
            int i = rd(), j = rd(), a = rd(), b = rd();
            if (enc) { i ^= lastans; j ^= lastans; }
            ++mcnt;
            int leaf = SZ + (mcnt - 1);
            buildLeaf(leaf, i, j, a % MOD, b % MOD);
            for (int v = leaf >> 1; v >= 1; v >>= 1) {
                if (!BUILT[v] && BUILT[v << 1] && BUILT[v << 1 | 1]) buildNode(v, v << 1, v << 1 | 1);
            }
        } else {
            int i = rd(), j = rd(), k = rd();
            if (enc) { i ^= lastans; j ^= lastans; k ^= lastans; }
            int L = SZ + (i - 1), R = SZ + j; // [L, R)
            int nl = 0, nr = 0;
            static int ql[80], qr[80];
            while (L < R) {
                if (L & 1) ql[nl++] = L++;
                if (R & 1) qr[nr++] = --R;
                L >>= 1; R >>= 1;
            }
            long long val = init[k];
            for (int t = 0; t < nl; ++t) val = applyNode(ql[t], k, val);
            for (int t = nr - 1; t >= 0; --t) val = applyNode(qr[t], k, val);
            lastans = (int)val;
            // 输出
            char tmp[16]; int tl = 0;
            if (val == 0) tmp[tl++] = '0';
            while (val > 0) { tmp[tl++] = char('0' + val % 10); val /= 10; }
            while (tl > 0) obuf[olen++] = tmp[--tl];
            obuf[olen++] = '\n';
            if (olen > (1 << 22) - 32) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
