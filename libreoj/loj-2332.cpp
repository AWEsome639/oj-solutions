#include <cstdio>

static const int BUF = 1 << 23;
static char buf[BUF];
static int bl = 0, bp = 0;
static inline int gc(){
    if (bp == bl) { bl = (int)fread(buf, 1, BUF, stdin); bp = 0; if (bl <= 0) return -1; }
    return buf[bp++];
}
static inline long long ri(){
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}
static inline char* wnum(char* p, long long v){
    if (v == 0) { *p++ = '0'; return p; }
    if (v < 0) { *p++ = '-'; v = -v; }
    char tmp[24]; int n = 0;
    while (v > 0) { tmp[n++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (n) *p++ = tmp[--n];
    return p;
}

static long long d[200005];   /* d[i] = A[i] - A[i-1], 1<=i<=N */
static char obuf[1 << 22];

int main(){
    long long N = ri(), Q = ri(), S = ri(), T = ri();
    long long prev = ri();     /* A[0] = 0 */
    for (long long i = 1; i <= N; i++) {
        long long a = ri();
        d[i] = a - prev;
        prev = a;
    }
    long long total = 0;
    for (long long i = 1; i <= N; i++) {
        long long x = d[i];
        if (x > 0) total -= S * x;        /* 爬升：降温 */
        else if (x < 0) total -= T * x;   /* 下沉：升温 */
    }
    char* p = obuf;
    for (long long j = 0; j < Q; j++) {
        long long L = ri(), R = ri(), X = ri();
        long long oldL = d[L], newL = oldL + X;
        if (oldL > 0) total += S * oldL; else if (oldL < 0) total += T * oldL;
        if (newL > 0) total -= S * newL; else if (newL < 0) total -= T * newL;
        d[L] = newL;
        if (R + 1 <= N) {
            long long oldR = d[R + 1], newR = oldR - X;
            if (oldR > 0) total += S * oldR; else if (oldR < 0) total += T * oldR;
            if (newR > 0) total -= S * newR; else if (newR < 0) total -= T * newR;
            d[R + 1] = newR;
        }
        p = wnum(p, total);
        *p++ = '\n';
        if (p > obuf + (1 << 22) - 64) { fwrite(obuf, 1, p - obuf, stdout); p = obuf; }
    }
    fwrite(obuf, 1, p - obuf, stdout);
    return 0;
}
