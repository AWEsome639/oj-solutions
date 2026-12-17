#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 1000000 + 5;
static char R[MAXN], T[MAXN];
static char U[2 * MAXN + 5];
static int z[2 * MAXN + 5];
static int run0[MAXN + 2], run9[MAXN + 2];

static int trailingZeros(const char* s, int n) {
    // reverse s into R
    for (int i = 0; i < n; ++i) R[i] = s[n - 1 - i];
    R[n] = 0;
    // first nonzero of R
    int x = 0;
    while (R[x] == '0') ++x;
    // build pattern T
    for (int i = 0; i < x; ++i) T[i] = '0';
    T[x] = (char)('0' + (10 - (R[x] - '0')));
    for (int i = x + 1; i < n; ++i) T[i] = (char)('0' + (9 - (R[i] - '0')));
    T[n] = 0;
    // U = T + '#' + R
    memcpy(U, T, n);
    U[n] = '#';
    memcpy(U + n + 1, R, n);
    int M = 2 * n + 1;
    U[M] = 0;
    // Z algorithm
    z[0] = M;
    int l = 0, r = 0;
    for (int i = 1; i < M; ++i) {
        int zi;
        if (i < r) {
            zi = z[i - l];
            if (zi > r - i) zi = r - i;
        } else zi = 0;
        while (i + zi < M && U[zi] == U[i + zi]) ++zi;
        z[i] = zi;
        if (i + zi > r) { l = i; r = i + zi; }
    }
    // suffix runs of zeros and nines in R
    run0[n] = run9[n] = 0;
    for (int i = n - 1; i >= 0; --i) {
        run0[i] = (R[i] == '0') ? run0[i + 1] + 1 : 0;
        run9[i] = (R[i] == '9') ? run9[i + 1] + 1 : 0;
    }
    int ans = 0;
    for (int p = 1; p < n; ++p) {
        int q = n - p;
        int m = p < q ? p : q;
        int e = z[n + 1 + p];
        if (e < m) {
            if (e > ans) ans = e;
        } else {
            bool carry = (x < m);
            int tailLen, tailStart;
            if (p < q) { tailLen = q - p; tailStart = 2 * p; }
            else if (p > q) { tailLen = p - q; tailStart = q; }
            else { tailLen = 0; tailStart = n; }
            int run = 0;
            if (tailLen > 0) {
                if (carry) { run = run9[tailStart]; if (run > tailLen) run = tailLen; }
                else { run = run0[tailStart]; if (run > tailLen) run = tailLen; }
            }
            int cand = m + run;
            if (cand > ans) ans = cand;
        }
    }
    return ans;
}

int main() {
    // fast input: read all stdin
    static char buf[1 << 25];
    size_t len = 0;
    while (len < sizeof(buf) - 1) {
        size_t r = fread(buf + len, 1, sizeof(buf) - 1 - len, stdin);
        if (r == 0) break;
        len += r;
    }
    buf[len] = 0;
    int outbufcap = 1 << 16;
    static char out[1 << 16];
    int outlen = 0;
    for (size_t i = 0; i < len; ) {
        while (i < len && (buf[i] < '0' || buf[i] > '9')) ++i;
        if (i >= len) break;
        size_t j = i;
        while (j < len && buf[j] >= '0' && buf[j] <= '9') ++j;
        int n = (int)(j - i);
        int res = trailingZeros(buf + i, n);
        char tmp[16]; int tl = 0;
        if (res == 0) tmp[tl++] = '0';
        while (res > 0) { tmp[tl++] = (char)('0' + res % 10); res /= 10; }
        if (outlen + tl + 1 > outbufcap) { fwrite(out, 1, outlen, stdout); outlen = 0; }
        for (int k = tl - 1; k >= 0; --k) out[outlen++] = tmp[k];
        out[outlen++] = '\n';
        i = j;
    }
    if (outlen) fwrite(out, 1, outlen, stdout);
    return 0;
}
