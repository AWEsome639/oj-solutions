// LOJ #10038 是重定向页：submittable:false，正文「题目详见 LOJ #2696，本题关闭提交」。
// 真实提交对象：LOJ #2696 「POI2012 R2」可怕的诗 / A Horrible Poem  (submittable:true)
//
// 题意：n(<=5e5) 个小写字母，q(<=2e6) 次询问子串 S[a..b] 的最短循环节长度。
//       循环节 B 的定义：A 可由 B 重复若干次得到 => |B| 必整除 |A|。
//       答案 = 子串最小循环节长度 m（m 必整除 L = b-a+1）。
//
// 做法：区间相等用双 64 位滚动哈希 O(1) 判定；用质因子贪心求 m：
//       令 len = L；对 L 的每个不同质因子 p：若 len/p 仍是循环节则 len /= p，反复；
//       一旦失败就停掉这个 p（此时 exp_p(len) = exp_p(m)，再除必失败）。
//       因为「循环节长度集合 = {d : d|L 且 m|d}」，贪心正确且与质因子顺序无关。
//       每询问至多 [log2(L)] 次成功 + 至多 6 次失败（2*3*5*7*11*13=30030<=5e5，
//       再乘 17 已超 5e5），即 <= 25 次哈希比较。
// 复杂度：O(n + q log n) 时间，约 18 MB 内存（4 个 64 位数组 16 MB + SPF 2 MB）。
// 注意：数组按 n 动态分配，不设固定上限，避免任何越界写；
//       哈希位移全部作用在 unsigned long long（64 位）上，移位量 < 64，无 UB。

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

namespace {

unsigned long long *h1, *h2, *pw1, *pw2;
int *spf;
char *s;

// ---------------- 快速输入 ----------------
const int IBUF_SZ = 1 << 16;
char ibuf[IBUF_SZ];
int ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, (size_t)sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c < 0) return 0;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

// ---------------- 快速输出 ----------------
const int OBUF_SZ = 1 << 16;
char obuf[OBUF_SZ];
int opos = 0;

inline void flushOut() {
    if (opos > 0) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
}

inline void writeInt(int x) {
    if (opos + 16 > OBUF_SZ) flushOut();
    char tmp[12];
    int t = 0;
    do {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    } while (x > 0);
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

// 64 位混淆，用来生成运行期随机底数
inline unsigned long long mix64(unsigned long long x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}

// 判定两段长度 len 的子串是否相等（0-indexed 起点 l1 / l2）
inline bool equalSeg(int l1, int l2, int len) {
    unsigned long long a1 = h1[l1 + len] - h1[l1] * pw1[len];
    unsigned long long b1 = h1[l2 + len] - h1[l2] * pw1[len];
    if (a1 != b1) return false;
    unsigned long long a2 = h2[l1 + len] - h2[l1] * pw2[len];
    unsigned long long b2 = h2[l2 + len] - h2[l2] * pw2[len];
    return a2 == b2;
}

}  // namespace

int main() {
    int n = readInt();
    if (n < 0) return 0;
    size_t cap = (size_t)n + 1;

    s = (char *)malloc(cap + 1);
    h1 = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    h2 = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    pw1 = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    pw2 = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    spf = (int *)malloc(cap * sizeof(int));
    if (!s || !h1 || !h2 || !pw1 || !pw2 || !spf) return 1;

    // 读入字符串（跳过空白）
    for (int i = 0; i < n; ) {
        int c = gc();
        if (c < 0) break;
        if (c > ' ') s[i++] = (char)c;
    }

    // 双 64 位滚动哈希（自然溢出，底数运行期随机，抗构造）
    unsigned long long seed = (unsigned long long)time((time_t *)0) * 1000003ULL;
    seed ^= (unsigned long long)(uintptr_t)s * 0x9E3779B97F4A7C15ULL;
    seed ^= (unsigned long long)clock();
    unsigned long long B1 = mix64(seed) | 1ULL;
    unsigned long long B2 = mix64(seed ^ 0x5DEECE66DULL) | 1ULL;

    pw1[0] = pw2[0] = 1ULL;
    h1[0] = h2[0] = 0ULL;
    for (int i = 0; i < n; i++) {
        unsigned long long v = (unsigned long long)(s[i] - 'a' + 1);
        pw1[i + 1] = pw1[i] * B1;
        h1[i + 1] = h1[i] * B1 + v;
        pw2[i + 1] = pw2[i] * B2;
        h2[i + 1] = h2[i] * B2 + v;
    }

    // 最小质因子表（显式清零，不依赖静态零初始化/哨兵）
    memset(spf, 0, cap * sizeof(int));
    for (int i = 2; i <= n; i++) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= (long long)n) {
                for (long long j = (long long)i * i; j <= (long long)n; j += i)
                    if (spf[j] == 0) spf[j] = (int)i;
            }
        }
    }

    int q = readInt();
    for (int qi = 0; qi < q; qi++) {
        int a = readInt() - 1;
        int b = readInt() - 1;
        int len = b - a + 1;

        if (len > 1) {
            int x = len;  // 还没处理过的质因子
            while (x > 1 && len > 1) {
                int p = spf[x];
                if (p == 0) break;  // 防御：理论上不会发生
                while (x % p == 0) x /= p;
                while (len % p == 0) {
                    int cand = len / p;
                    // cand 是循环节 <=> s[a .. b-cand] == s[a+cand .. b]
                    if (equalSeg(a, a + cand, len - cand)) {
                        len = cand;
                    } else {
                        break;
                    }
                }
            }
        }
        writeInt(len);
    }
    flushOut();
    return 0;
}
