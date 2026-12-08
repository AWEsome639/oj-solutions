// UOJ #700 【候选队互测2022】可爱多的字符串 —— b 版（b 轮：I/O 与 32 位算术优化）
//
// 算法与 a 版（uoj-700.cpp）完全一致，只动常数，不动渐近：
//   按左端点 l 分组 -> 组内 KMP 一次算到 maxr_l -> 前缀和 O(1) 回答该组询问
//   复杂度 O( sum_l (maxr_l - l + 1) + m )，最坏 O(n^2)
//
// 相对 a 版的三处改动（语义等价，逐字节输出相同）：
//   1) fread 整块读 + 手写无符号整数解析，替掉 scanf（满规模 4e5 个数时明显）
//   2) 前缀和改成纯 32 位无符号乘加：mod 2^32 本来就是 unsigned 的自然回绕，
//      不再需要 u64 中转 + & 0xffffffff（a 版那两处掩码是冗余保险，见 md M3）
//   3) fwrite 整块写，替掉逐行 printf
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;

static char ibuf[1 << 25], obuf[1 << 22];   // 32 MB 读缓冲 / 4 MB 写缓冲
static size_t ipos = 0, ilen = 0, opos = 0;

static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') x = x * 10 + (ibuf[ipos++] - '0');
    return x;
}
static inline unsigned readUInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    unsigned x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') x = x * 10u + (unsigned)(ibuf[ipos++] - '0');
    return x;
}
static inline void writeUInt(unsigned v) {
    char tmp[12]; int t = 0;
    do { tmp[t++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (t) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
    if (opos > (1 << 22) - 16) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

static char S_[MAXN];
static int fail_[MAXN], dep_[MAXN];
static unsigned int pref_[MAXN], w_[MAXN], ans_[MAXN];

int main() {
    ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    while (ipos < ilen && (ibuf[ipos] == ' ' || ibuf[ipos] == '\n' || ibuf[ipos] == '\r' || ibuf[ipos] == '\t')) ipos++;
    memcpy(S_ + 1, ibuf + ipos, (size_t)n);
    ipos += (size_t)n;
    for (int i = 1; i <= n; i++) w_[i] = readUInt();

    // 按左端点分组（数组链表，零动态分配）
    static int head[MAXN], nxt[MAXN * 2], qr[MAXN * 2], qid[MAXN * 2];
    for (int i = 0; i <= n; i++) head[i] = -1;
    for (int k = 0; k < m; k++) {
        int l = readInt(), r = readInt();
        qr[k] = r; qid[k] = k; nxt[k] = head[l]; head[l] = k;
    }

    for (int l = 1; l <= n; l++) {
        if (head[l] < 0) continue;
        int maxr = 0;
        for (int e = head[l]; e >= 0; e = nxt[e]) if (qr[e] > maxr) maxr = qr[e];
        const int L = maxr - l + 1;
        const char *T = S_ + l;              // T[0..L-1]

        fail_[0] = 0; dep_[0] = 1;
        pref_[0] = 0;
        pref_[1] = w_[l];
        for (int j = 1; j < L; j++) {
            int k = fail_[j - 1];
            const char cj = T[j];
            while (k > 0 && cj != T[k]) k = fail_[k - 1];
            if (cj == T[k]) k++;
            fail_[j] = k;
            const int d = (k > 0 ? dep_[k - 1] : 0) + 1;
            dep_[j] = d;
            // mod 2^32 由 unsigned 自然回绕完成（a 版用 u64 中转 + 掩码，结果相同）
            pref_[j + 1] = pref_[j] + w_[l + j] * (unsigned)d;
        }
        for (int e = head[l]; e >= 0; e = nxt[e]) ans_[qid[e]] = pref_[qr[e] - l + 1];
    }
    for (int k = 0; k < m; k++) writeUInt(ans_[k]);
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
