// LOJ 10116 「一本通 4.1 练习 1」清点人数
// 树状数组维护每节车厢人数，A m 查询前缀和 [1..m]，B/C 单点加/减。
// 200ms 限制，故用 fread 快读 + 缓冲输出。
#include <cstdio>
using namespace std;

static const int MAXN = 500005;
static int n, k;
static long long bit[MAXN];

static inline void add(int i, long long v) {
    for (; i <= n; i += i & (-i)) bit[i] += v;
}
static inline long long qry(int i) {
    long long s = 0;
    for (; i > 0; i -= i & (-i)) s += bit[i];
    return s;
}

static char ib[1 << 20], ob[1 << 20];
static int ip = 0, il = 0;
static char *op = ob;

static inline int gc() {
    if (ip == il) { il = (int)fread(ib, 1, sizeof(ib), stdin); ip = 0; if (il <= 0) return -1; }
    return ib[ip++];
}
static inline bool rdInt(long long &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) {
        if (c == 'A' || c == 'B' || c == 'C') break;
        c = gc();
    }
    if (c == -1) return false;
    if (c == 'A' || c == 'B' || c == 'C') { x = c; return true; }   // 'A'/'B'/'C' 用作事件标识
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = v;
    return true;
}
static inline void flushOut() { if (op != ob) { fwrite(ob, 1, op - ob, stdout); op = ob; } }
static inline void wn(long long v) {
    if (op - ob > (int)sizeof(ob) - 32) flushOut();
    char t[24]; int m = 0;
    if (v < 0) { *op++ = '-'; v = -v; }   // 防御：合法数据不出现负人数
    if (v == 0) t[m++] = '0';
    while (v) { t[m++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (m--) *op++ = t[m];
    *op++ = '\n';
}

int main() {
    long long a, b;
    if (!rdInt(a)) return 0;
    if (!rdInt(b)) return 0;
    n = (int)a; k = (int)b;
    for (int e = 0; e < k; e++) {
        long long typ;
        if (!rdInt(typ)) break;
        if (typ == 'A') {
            long long m;
            if (!rdInt(m)) break;
            if (m > n) m = n;
            if (m < 0) m = 0;
            wn(qry((int)m));
        } else {
            long long m, p;
            if (!rdInt(m)) break;
            if (!rdInt(p)) break;
            add((int)m, typ == 'B' ? p : -p);
        }
    }
    flushOut();
    return 0;
}
