// UOJ #571 【CSP-S 2020】动物园
// 判据：第 p 位可自由取值 <=> (orv 的第 p 位为 1) 或 (p 从未在规则中出现)
//   理由：q_i 互不相同，故「p 的所有 q 都在 S 里」<=> 「orv 的第 p 位为 1」。
// 答案 = 2^f - n（f 为自由位数；n 只已在园里的动物本身也在这 2^f 个之中）。
#include <cstdio>

static const int BUFSZ = 1 << 24;
static char buf[BUFSZ];
static int bpos = 0, blen = 0;

static inline int gc() {
    if (bpos == blen) {
        blen = (int)fread(buf, 1, BUFSZ, stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return buf[bpos++];
}

static inline bool readUll(unsigned long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    unsigned long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (unsigned long long)(c - '0'); c = gc(); }
    out = v;
    return true;
}

int main() {
    unsigned long long n = 0, m = 0, c = 0, k = 0;
    if (!readUll(n)) return 0;
    readUll(m); readUll(c); readUll(k);

    unsigned long long orv = 0;
    for (unsigned long long i = 0; i < n; i++) {
        unsigned long long x = 0;
        readUll(x);
        orv |= x;
    }

    bool appears[64];
    for (int i = 0; i < 64; i++) appears[i] = false;
    for (unsigned long long j = 0; j < m; j++) {
        unsigned long long p = 0, q = 0;
        readUll(p); readUll(q);
        if (p < 64ULL) appears[p] = true;
    }

    int fre = 0;
    for (int p = 0; p < (int)k; p++) {
        bool bitSet = ((orv >> p) & 1ULL) != 0;
        if (bitSet || !appears[p]) fre++;
    }

    unsigned __int128 tot = ((unsigned __int128)1) << fre;
    unsigned __int128 ans = tot - (unsigned __int128)n;

    if (ans == 0) { printf("0\n"); return 0; }
    char s[50];
    int len = 0;
    while (ans > 0) { s[len++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
    for (int i = len - 1; i >= 0; i--) putchar(s[i]);
    putchar('\n');
    return 0;
}
