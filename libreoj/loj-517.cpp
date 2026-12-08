// LOJ 517 「LibreOJ β Round #2」计算几何瞎暴力
// 结构：
//   * 全局异或标记 x：真实值 = 存储值 ^ x（存储值在"加入缓存"时定死）。
//   * 已排序段（前 pos 个）放在 0/1 Trie 中；Trie 叶子按 (存储值 ^ dx) 升序排列，
//     dx = 最近一次排序时的异或标记。于是"数组顺序"就是 Trie 的 DFS 顺序（隐式，
//     排序完全不用重构，只改 dx）。
//   * 未排序段（pos+1..n）用缓存数组 + 30 个逐位前缀个数数组。
// 区间和：Trie 上求"DFS 序前 k 个元素之和"（O(30*popcount)），缓存段 O(30)。
// Trie 结点用一整块 arena 存放（id 即 arena 偏移），元信息与逐位计数相邻，
// 每次访问只碰 1~2 条 cache line；计数按深度变长（深度 d 只需低 B-d 位）。
// 求和公式：sum = cnt*(p^X) + sumLow - 2*Σ_{j∈(X&mask)} 2^j * c_j
#include <bits/stdc++.h>
using namespace std;

static const int B = 30;
static const int ARENA = 46000000;    // int32 单元
static const int MAXV = 200005;

static int arena[ARENA];
static int arenaTop = 0;

static int gen_ = 1;   // 每次全局异或 +1（用于结点和缓存）
static int curX = 0;    // 当前全局异或标记

static inline int newNode(int d) {
    int id = arenaTop;
    arenaTop += 8 + (B - d);
    arena[id] = -1; arena[id + 1] = -1; arena[id + 2] = 0;
    arena[id + 3] = 0; arena[id + 4] = 0;
    arena[id + 5] = 0; arena[id + 6] = 0; arena[id + 7] = 0;
    return id;
}

static inline void trieInsert(int v) {
    // root (id 0, 深度 0)
    int id = 0;
    arena[id + 2]++;
    {
        long long sl = (long long)(unsigned)arena[id + 3] | ((long long)arena[id + 4] << 32);
        sl += v;
        arena[id + 3] = (int)(unsigned)(sl & 0xffffffffLL);
        arena[id + 4] = (int)(sl >> 32);
    }
    if (arena[id + 5] == gen_) {
        long long cs = (long long)(unsigned)arena[id + 6] | ((long long)arena[id + 7] << 32);
        cs += (long long)(v ^ curX);
        arena[id + 6] = (int)(unsigned)(cs & 0xffffffffLL);
        arena[id + 7] = (int)(cs >> 32);
    }
    {
        int t = v, base = id + 8;
        while (t) { int j = __builtin_ctz(t); t &= t - 1; arena[base + j]++; }
    }
    for (int d = 0; d < B; d++) {
        int b = B - 1 - d;
        int bit = (v >> b) & 1;
        int nxt = arena[id + bit];
        if (nxt < 0) {
            nxt = newNode(d + 1);
            arena[id + bit] = nxt;
        }
        id = nxt;
        arena[id + 2]++;
        if (arena[id + 5] == gen_) {
            long long cs = (long long)(unsigned)arena[id + 6] | ((long long)arena[id + 7] << 32);
            cs += (long long)(v ^ curX);
            arena[id + 6] = (int)(unsigned)(cs & 0xffffffffLL);
            arena[id + 7] = (int)(cs >> 32);
        }
        int rem = B - d - 1;
        if (rem > 0) {
            int low = v & ((1 << rem) - 1);
            long long sl = (long long)(unsigned)arena[id + 3] | ((long long)arena[id + 4] << 32);
            sl += low;
            arena[id + 3] = (int)(unsigned)(sl & 0xffffffffLL);
            arena[id + 4] = (int)(sl >> 32);
            int base = id + 8, t = low;
            while (t) { int j = __builtin_ctz(t); t &= t - 1; arena[base + j]++; }
        }
    }
}

// 深度 d、键前缀 p（高位就位）的子树在标记 X 下的真实值之和
static inline long long subtreeSum(int id, int d, int p, int X) {
    if (arena[id + 5] == gen_)
        return (long long)(unsigned)arena[id + 6] | ((long long)arena[id + 7] << 32);
    int cnt = arena[id + 2];
    if (cnt == 0) return 0;
    int rem = B - d;
    int mask = rem ? ((1 << rem) - 1) : 0;
    long long res = (long long)cnt * (long long)(p ^ X);
    res += (long long)(unsigned)arena[id + 3] | ((long long)arena[id + 4] << 32);
    int xl = X & mask;
    if (xl) {
        int base = id + 8, t = xl;
        while (t) {
            int j = __builtin_ctz(t); t &= t - 1;
            res -= 2LL * ((long long)arena[base + j] << j);
        }
    }
    arena[id + 5] = gen_;
    arena[id + 6] = (int)(unsigned)(res & 0xffffffffLL);
    arena[id + 7] = (int)(res >> 32);
    return res;
}

static long long GetNum(int id, int d, int p, int k, int X, int dx) {
    if (k <= 0 || id < 0) return 0;
    if (k >= arena[id + 2]) return subtreeSum(id, d, p, X);
    if (d >= B) return (long long)k * (long long)(p ^ X);
    int b = B - 1 - d;
    int first = (dx >> b) & 1;
    int cF = arena[id + first];
    int cS = arena[id + (1 - first)];
    int pF = p | (first << b);
    int pS = p | ((1 - first) << b);
    if (cF < 0) return GetNum(cS, d + 1, pS, k, X, dx);   // 第一个孩子为空，全在第二个孩子里
    int sF = arena[cF + 2];
    if (k <= sF) return GetNum(cF, d + 1, pF, k, X, dx);
    return subtreeSum(cF, d + 1, pF, X) + GetNum(cS, d + 1, pS, k - sF, X, dx);
}

/* ---- 快速读入 ---- */
static char *ibuf; static size_t ipos_ = 0, ilen_ = 0;
static inline int gc() {
    if (ipos_ == ilen_) { ilen_ = fread(ibuf, 1, 1 << 20, stdin); ipos_ = 0; if (!ilen_) return -1; }
    return ibuf[ipos_++];
}
static inline int readInt() {
    int c = gc(); while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static int a[MAXV];
static int sortbuf[MAXV];
static int pre[MAXV][B];

int main() {
    ibuf = (char *)malloc(1 << 20);
    int n = readInt();
    if (n <= 0) return 0;
    int x = 0, dx = 0, tmpx = 0, pos = 0;
    for (int i = 1; i <= n; i++) {
        int v = readInt();
        a[i] = v ^ x;
        int av = a[i];
        for (int j = 0; j < B; j++) pre[i][j] = pre[i - 1][j] + ((av >> j) & 1);
    }
    // 初始化 root
    arenaTop = 0;
    arena[0] = -1; arena[1] = -1; arena[2] = 0; arena[3] = 0; arena[4] = 0;
    arena[5] = 0; arena[6] = 0; arena[7] = 0;
    arenaTop = 8 + B;

    int m = readInt();
    static char outbuf[1 << 22]; int opos = 0;
    while (m--) {
        int op = readInt();
        if (op == 1) {
            int v = readInt();
            ++n;
            a[n] = v ^ x;
            int av = a[n];
            for (int j = 0; j < B; j++) pre[n][j] = pre[n - 1][j] + ((av >> j) & 1);
        } else if (op == 3) {
            int g = readInt();
            x ^= g; tmpx ^= g; curX = x; gen_++;
        } else if (op == 4) {
            if (pos < n) {
                // 按值排序后插入：让 Trie 的结点分配近似 DFS 序，子树在内存中连续
                int cnt = n - pos;
                memcpy(sortbuf, a + pos + 1, sizeof(int) * cnt);
                sort(sortbuf, sortbuf + cnt);
                for (int i = 0; i < cnt; i++) trieInsert(sortbuf[i]);
                pos = n;
            }
            dx ^= tmpx; tmpx = 0;
        } else {
            int l = readInt(), r = readInt();
            long long res = 0;
            if (r <= pos) {
                res = GetNum(0, 0, 0, r, x, dx) - GetNum(0, 0, 0, l - 1, x, dx);
            } else if (l > pos) {
                int len = r - l + 1;
                for (int j = 0; j < B; j++) {
                    int ones = pre[r][j] - pre[l - 1][j];
                    res += (long long)(((x >> j) & 1) ? (len - ones) : ones) << j;
                }
            } else {
                res = GetNum(0, 0, 0, pos, x, dx) - GetNum(0, 0, 0, l - 1, x, dx);
                int len = r - pos;
                for (int j = 0; j < B; j++) {
                    int ones = pre[r][j] - pre[pos][j];
                    res += (long long)(((x >> j) & 1) ? (len - ones) : ones) << j;
                }
            }
            char tmp[24]; int tl = 0;
            if (res == 0) tmp[tl++] = '0';
            while (res > 0) { tmp[tl++] = char('0' + res % 10); res /= 10; }
            while (tl > 0) outbuf[opos++] = tmp[--tl];
            outbuf[opos++] = '\n';
        }
    }
    fwrite(outbuf, 1, opos, stdout);
    return 0;
}
