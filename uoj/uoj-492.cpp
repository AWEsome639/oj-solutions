// UOJ #492 【CSP-S 2019】划分
// 标准 IO，含 main（附件 404 => 非函数式）
// 做法：单调队列优化 DP
//   s[i] 前缀和；对每个 i 取「最大的 j 满足 s[j]+f[j] <= s[i]」，
//   其中 f[j] = s[j]-s[p[j]] 为最优划分下 j 的最后一段和。
//   g[j] = s[j]+f[j] = 2*s[j]-s[p[j]]。队列内 g 单调递增，
//   前端滑出（贪心取最大可行下标），后端按 g 弹出被支配元素。
//   答案 = 沿 p[] 回溯的各段平方和（__int128）。
#include <cstdio>
#include <cstdlib>
#include <cstring>

typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

static const int IBUFSZ = 1 << 22;
static char ibuf[IBUFSZ];
static size_t ipos = 0, ilen = 0;

static inline bool refill() {
    ilen = fread(ibuf, 1, IBUFSZ, stdin);
    ipos = 0;
    return ilen > 0;
}
static inline int gc() {
    if (ipos == ilen) { if (!refill()) return -1; }
    return (unsigned char)ibuf[ipos++];
}
// 读非负整数（输入全部非负）
static inline bool readUll(ull &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    ull v = 0;
    while (c >= '0' && c <= '9') { v = v * 10u + (ull)(c - '0'); c = gc(); }
    out = v;
    return true;
}

static char obuf[1 << 16];
static size_t opos = 0;
static inline void oputc(char c) {
    if (opos == sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    obuf[opos++] = c;
}
static inline void printLLL(lll v) {
    if (v == 0) { oputc('0'); return; }
    char tmp[64];
    int t = 0;
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (t > 0) oputc(tmp[--t]);
}
static inline void oflush() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }

int main() {
    ull un = 0, utype = 0;
    if (!readUll(un) || !readUll(utype)) return 0;
    const int n = (int)un;
    const int type = (int)utype;
    if (n <= 0) { oputc('0'); oputc('\n'); oflush(); return 0; }

    // 内存：s(n+1)*8 + p(n+1)*4 + q(n+2)*4 <= 1GB（n=4e7 时约 640MB）
    ll  *s = (ll *)malloc(sizeof(ll)  * (size_t)(n + 1));
    int *p = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *q = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    if (!s || !p || !q) return 1;

    s[0] = 0;
    if (type == 0) {
        for (int i = 1; i <= n; ++i) {
            ull a = 0;
            readUll(a);
            s[i] = s[i - 1] + (ll)a;
        }
    } else {
        ull x = 0, y = 0, z = 0, b1 = 0, b2 = 0, m = 0;
        readUll(x); readUll(y); readUll(z);
        readUll(b1); readUll(b2); readUll(m);
        const int mm = (int)m;
        int *pp = (int *)malloc(sizeof(int) * (size_t)(mm + 1));
        ll  *pl = (ll *)malloc(sizeof(ll)  * (size_t)(mm + 1));
        ll  *pr = (ll *)malloc(sizeof(ll)  * (size_t)(mm + 1));
        if (!pp || !pl || !pr) return 1;
        for (int j = 1; j <= mm; ++j) {
            ull a = 0, b = 0, c = 0;
            readUll(a); readUll(b); readUll(c);
            pp[j] = (int)a; pl[j] = (ll)b; pr[j] = (ll)c;
        }
        const ull MASK = (1ull << 30) - 1;
        int seg = 1;
        ull bm2 = b1, bm1 = b2;
        for (int i = 1; i <= n; ++i) {
            ull bi;
            if (i == 1) bi = b1;
            else if (i == 2) bi = b2;
            else {
                bi = (x * bm1 + y * bm2 + z) & MASK;
                bm2 = bm1;
                bm1 = bi;
            }
            while (seg < mm && i > pp[seg]) ++seg;
            ull ai = bi % (ull)(pr[seg] - pl[seg] + 1) + (ull)pl[seg];
            s[i] = s[i - 1] + (ll)ai;
        }
        free(pp); free(pl); free(pr);
    }

    // 单调队列 DP
    p[0] = 0;
    int head = 0, tail = 0;
    q[0] = 0;
    for (int i = 1; i <= n; ++i) {
        // 前端：找最大的 j 使 g[j] <= s[i]
        while (head < tail) {
            int nx = q[head + 1];
            if (2 * s[nx] - s[p[nx]] <= s[i]) ++head;
            else break;
        }
        const int j = q[head];
        p[i] = j;
        const ll gi = 2 * s[i] - s[j];
        // 后端：弹出 g >= gi 的元素（被 i 支配）
        while (tail >= head) {
            int bt = q[tail];
            if (2 * s[bt] - s[p[bt]] >= gi) --tail;
            else break;
        }
        q[++tail] = i;
    }

    // 回溯求答案
    lll ans = 0;
    int cur = n;
    while (cur > 0) {
        ll d = s[cur] - s[p[cur]];
        ans += (lll)d * (lll)d;
        cur = p[cur];
    }
    printLLL(ans);
    oputc('\n');
    oflush();
    free(s); free(p); free(q);
    return 0;
}
