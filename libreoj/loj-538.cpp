// LOJ 538 「LibreOJ NOIP Round #1」数列递推
// a_{i+2} = k*a_{i+1} + a_i (k>=1)。
// 关键：一旦出现相邻两项同号且非零，之后同号且绝对值严格递增（k>=1 时易证），
// 故尾部单调：索引超过某点后极值只可能取在 S 的最大/最小元素上。
// 交替相位里 |a| 不增（k=1: |a_{i+2}|=||a_i|-|a_{i+1}||；k>=2: 需 |a_i|>k|a_{i+1}|），
// 所以前段绝对值 <= max(|a0|,|a1|) <= 1e7。只需精确算到 |a_T| > 1e12 即足够比较。
#include <cstdio>
#include <cstring>
#include <cstdlib>

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline long long readLL() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static int m;
static long long S[100005];
static long long v[300];

static char obuf[1 << 22];
static int opos = 0;
static inline void wc(char c) { if (opos == (int)sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; } obuf[opos++] = c; }
static void writeLL(long long x) {
    char t[24]; int nn = 0;
    if (x == 0) t[nn++] = '0';
    while (x > 0) { t[nn++] = (char)('0' + x % 10); x /= 10; }
    while (nn) wc(t[--nn]);
}

int main() {
    m = (int)readLL();
    for (int i = 0; i < m; i++) S[i] = readLL();
    int qn = (int)readLL();
    for (int q = 0; q < qn; q++) {
        long long a0 = readLL(), a1 = readLL(), k = readLL();
        long long smax = S[m - 1];
        if (a0 == 0 && a1 == 0) {
            writeLL(S[0]); wc(' '); writeLL(S[0]); wc('\n');
            continue;
        }
        int T = 0;
        v[0] = a0;
        if (smax >= 1) { v[1] = a1; T = 1; }
        const long long BIGV = 1000000000000LL;
        while (T < 250 && (long long)T < smax) {
            if (v[T] > BIGV || v[T] < -BIGV) break;
            v[T + 1] = k * v[T] + v[T - 1];
            T++;
        }
        // head = S 中 <= T 的元素；beyond = 其余
        int k0 = 0;
        while (k0 < m && S[k0] <= (long long)T) k0++;
        // 求 head 上的最大/最小（并列取最小索引，因按索引升序遍历，用严格不等号更新）
        int bestMaxI = -1, bestMinI = -1;
        long long bestMaxV = 0, bestMinV = 0;
        for (int i = 0; i < k0; i++) {
            long long val = v[S[i]];
            if (bestMaxI < 0 || val > bestMaxV) { bestMaxV = val; bestMaxI = (int)S[i]; }
            if (bestMinI < 0 || val < bestMinV) { bestMinV = val; bestMinI = (int)S[i]; }
        }
        if (k0 == m) {  // 全部已知
            writeLL(bestMaxI); wc(' '); writeLL(bestMinI); wc('\n');
            continue;
        }
        int tailSign = (v[T] > 0) ? 1 : -1;
        int maxAns, minAns;
        if (tailSign > 0) {
            maxAns = (int)S[m - 1];
            minAns = (bestMinI >= 0) ? bestMinI : (int)S[k0];
        } else {
            minAns = (int)S[m - 1];
            maxAns = (bestMaxI >= 0) ? bestMaxI : (int)S[k0];
        }
        writeLL(maxAns); wc(' '); writeLL(minAns); wc('\n');
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
