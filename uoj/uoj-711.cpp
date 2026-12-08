#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>

namespace io {
const int BUFSZ = 1 << 20;
char buf[BUFSZ];
int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFSZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;  /* caller must treat as fatal: input exhausted */
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}
}  // namespace io

static const int MAXN = 1000000 + 5;
static const int MAXV = 1000000 + 1;

int a[MAXN];
int prv[MAXN];
int nxt[MAXN];
unsigned char firstOcc[MAXN];
int head[MAXN + 2];   /* bucket keyed by nxt[x] (1..n+1) */
int linkNext[MAXN];   /* x's successor inside its bucket */
int lastPos[MAXV];    /* last position of each value */

int main() {
    int n = io::readInt();
    int l = io::readInt();
    int r = io::readInt();
    if (n < 3 || l <= 1 || l > r || r >= n) return 1; /* invalid input: no output */
    for (int i = 1; i <= n; ++i) {
        int v = io::readInt();
        if (v < 1 || v > 1000000) return 1;
        a[i] = v;
    }

    const int NO = n + 1;
    for (int i = 1; i <= n; ++i) {
        nxt[i] = NO;
        prv[i] = 0;
    }
    for (int i = 1; i <= n; ++i) {
        int v = a[i];
        int p = lastPos[v];
        if (p == 0) {
            firstOcc[i] = 1;
            prv[i] = 0;
        } else {
            firstOcc[i] = 0;
            prv[i] = p;
            nxt[p] = i;
        }
        lastPos[v] = i;
    }

    /* A valid cut (x,y) needs:
       x is the FIRST occurrence of a[x], y is the LAST occurrence of a[y],
       no a[x] inside (x,y]  <=> nxt[x] > y,
       no a[y] inside [x,y)  <=> prv[y] < x.
       For fixed y keep M = max eligible x (first occurrence, nxt[x] > y). */
    for (int x = 1; x < l; ++x) {
        if (firstOcc[x]) {
            int k = nxt[x];
            linkNext[x] = head[k];
            head[k] = x;
        }
    }

    int best = INT_MAX;
    int M = 0;
    for (int y = n; y >= r + 1; --y) {
        for (int x = head[y + 1]; x != 0; x = linkNext[x])
            if (x > M) M = x;
        if (nxt[y] == NO && M > prv[y]) {
            int len = y - M + 1;
            if (len < best) best = len;
        }
    }
    if (best == INT_MAX) {
        fputs("-1\n", stdout);
    } else {
        printf("%d\n", best);
    }
    return 0;
}
