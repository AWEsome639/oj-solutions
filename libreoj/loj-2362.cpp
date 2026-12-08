// LOJ-2362 「NOIP2016」蚯蚓
// 三段单调队列：初始排序后的原蚯蚓、每次切出的第一段、第二段。
// 维护全局增量 add（所有存活蚯蚓共同增加的长度），队列里存「插入时真实长度 - add」。
// 每秒取三队队首最大值切开：floor(x*u/v) 与 x-floor(x*u/v)，add += q 后入队。
// 两段切出的序列各自非增（cut <= 上秒切值 + q，而 add 恰好 +q），故三队归并即降序。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;
static inline int readInt() {
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return 0;
        }
        if (ibuf[ipos] >= '0' && ibuf[ipos] <= '9') break;
        ++ipos;
    }
    int x = 0;
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

static char obuf[1 << 22];
static int olen = 0;
static inline void flushOut() {
    if (olen > 0) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}
static inline void writeChar(char c) {
    if (olen >= (int)sizeof(obuf)) flushOut();
    obuf[olen++] = c;
}
static inline void writeLL(long long x) {
    if (x == 0) { writeChar('0'); return; }
    char tmp[24];
    int t = 0;
    if (x < 0) { writeChar('-'); x = -x; }
    while (x > 0) { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) { if (olen >= (int)sizeof(obuf)) flushOut(); obuf[olen++] = tmp[--t]; }
}

int main() {
    int n = readInt(), m = readInt(), q = readInt();
    long long u = readInt(), v = readInt();
    int t = readInt();
    if (n <= 0 || t <= 0) return 0;

    vector<int> q1(n);
    for (int i = 0; i < n; ++i) q1[i] = readInt();
    sort(q1.begin(), q1.end(), greater<int>());

    vector<int> q2((size_t)m), q3((size_t)m);
    int h1 = 0, t1 = n, h2 = 0, t2 = 0, h3 = 0, t3 = 0;
    long long add = 0;

    bool firstOut = true;
    for (int sec = 1; sec <= m; ++sec) {
        long long best = -1;
        int which = 0;
        if (h1 < t1) { long long x = (long long)q1[h1] + add; if (x > best) { best = x; which = 1; } }
        if (h2 < t2) { long long x = (long long)q2[h2] + add; if (x > best) { best = x; which = 2; } }
        if (h3 < t3) { long long x = (long long)q3[h3] + add; if (x > best) { best = x; which = 3; } }
        if (which == 1) ++h1; else if (which == 2) ++h2; else ++h3;

        long long x = best;
        long long c1 = x * u / v;
        long long c2 = x - c1;
        add += q;
        q2[t2++] = (int)(c1 - add);
        q3[t3++] = (int)(c2 - add);

        if (sec % t == 0) {
            if (!firstOut) writeChar(' ');
            firstOut = false;
            writeLL(x);
        }
    }
    writeChar('\n');

    bool firstOut2 = true;
    long long rank = 0;
    long long total = (long long)n + m;
    while (h1 < t1 || h2 < t2 || h3 < t3) {
        long long best = -1;
        int which = 0;
        if (h1 < t1) { long long x = (long long)q1[h1] + add; if (x > best) { best = x; which = 1; } }
        if (h2 < t2) { long long x = (long long)q2[h2] + add; if (x > best) { best = x; which = 2; } }
        if (h3 < t3) { long long x = (long long)q3[h3] + add; if (x > best) { best = x; which = 3; } }
        if (which == 1) ++h1; else if (which == 2) ++h2; else ++h3;
        ++rank;
        if (rank % t == 0) {
            if (!firstOut2) writeChar(' ');
            firstOut2 = false;
            writeLL(best);
        }
    }
    (void)total;
    writeChar('\n');
    flushOut();
    return 0;
}
