// UOJ #624 【统一省选2021 A/B卷】卡牌游戏
//
// n 张卡牌，第 i 张正面 a_i、背面 b_i，初始正面朝上，至多翻 m 张。
// 最小化最终朝上 n 个数的极差。a 已按升序给出，2n 个数互不相同。
//
// 关键观察：若最终所有数都在窗口 [L,R] 内，则
//   a_i ∉ [L,R] 的卡必须翻面（其 b_i 必须也在 [L,R]），而未翻的卡取正面。
// 由于 a 有序，{i : a_i < L} 是前缀、{i : a_i > R} 是后缀，
// 故翻面集合必为「前缀 ∪ 后缀」，翻面次数 = p + q（p = #a_i<L, q = #a_i>R）。
// 于是判定 D 可行 <=> 存在 L（取遍 2n 个数值）使 R = L + D 满足：
//   p + q <= m，且前缀/后缀中被翻的 b 都落在 [L,R] 内（用 b 的前缀/后缀 min-max 判定）。
// 可行性对 D 单调 => 二分答案，每次 O(n) 双指针。总 O(n log V)。
#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MAXN = 1000000 + 5;
static const int INF = 0x7fffffff;

int n, m;
int a[MAXN], b[MAXN];
int bs[MAXN];          // b 的排序副本
int pmax[MAXN], pmin[MAXN];   // b[0..p-1] 的 max / min
int smax[MAXN], smin[MAXN];   // b[n-q..n-1] 的 max / min
int V[2 * MAXN];       // 2n 个数合并后的升序表

/* ---------- 快速读入 ---------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = v;
    return true;
}

// 判定：是否存在窗口宽 D 容纳一组合法选择
static bool check(long long D) {
    int p = 0;      // #(a_i < L)
    int q = n;      // #(a_i > R)
    for (int idx = 0; idx < n + n; ++idx) {
        long long L = V[idx];
        long long R = L + D;
        while (p < n && (long long)a[p] < L) ++p;
        if (p > m) return false;          // 之后 L 只会更大，p 不减
        while (q > 0 && (long long)a[n - q] <= R) --q;   // 收缩到 a[n-q..n-1] 全部 > R
        if (p + q > m) continue;
        if (p > 0 && (pmax[p] > R || pmin[p] < L)) continue;
        if (q > 0 && (smax[q] > R || smin[q] < L)) continue;
        return true;
    }
    return false;
}

int main() {
    if (!readInt(n) || !readInt(m)) return 0;
    for (int i = 0; i < n; ++i) readInt(a[i]);
    for (int i = 0; i < n; ++i) readInt(b[i]);

    // b 的族前缀 / 后缀 min-max（按卡牌下标顺序，a 已升序）
    pmax[0] = -INF; pmin[0] = INF;
    for (int p = 1; p <= n; ++p) {
        int v = b[p - 1];
        pmax[p] = v > pmax[p - 1] ? v : pmax[p - 1];
        pmin[p] = v < pmin[p - 1] ? v : pmin[p - 1];
    }
    smax[0] = -INF; smin[0] = INF;
    for (int q = 1; q <= n; ++q) {
        int v = b[n - q];
        smax[q] = v > smax[q - 1] ? v : smax[q - 1];
        smin[q] = v < smin[q - 1] ? v : smin[q - 1];
    }

    // 合并两个有序表得到 2n 个数
    memcpy(bs, b, sizeof(int) * (size_t)n);
    std::sort(bs, bs + n);
    {
        int i = 0, j = 0, t = 0;
        while (i < n && j < n) V[t++] = (a[i] < bs[j]) ? a[i++] : bs[j++];
        while (i < n) V[t++] = a[i++];
        while (j < n) V[t++] = bs[j++];
    }

    long long lo = -1, hi = (long long)V[n + n - 1] - (long long)V[0]; // hi 必可行
    while (lo + 1 < hi) {
        long long mid = lo + ((hi - lo) >> 1);
        if (check(mid)) hi = mid; else lo = mid;
    }
    printf("%lld\n", hi);
    return 0;
}
