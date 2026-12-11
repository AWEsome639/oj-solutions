// POI2010 Pilots: longest substring whose max-min <= t
#include <cstdio>
#include <cstdlib>

static char buf[1 << 20];
static int ptr = 0, sz = 0;

static inline int gc() {
    if (ptr >= sz) {
        sz = (int)fread(buf, 1, sizeof(buf), stdin);
        ptr = 0;
        if (sz <= 0) return -1;
    }
    return buf[ptr++];
}

static inline int getint() {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return 0; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

int main() {
    int t = getint();
    int n = getint();
    if (n <= 0) { printf("0\n"); return 0; }

    static int a[3000005];
    for (int i = 0; i < n; ++i) a[i] = getint();

    /* two monotone deques: indices of window max / window min */
    static int qmax[3000005], qmin[3000005];
    int hmax = 0, tmax = 0, hmin = 0, tmin = 0;
    int left = 0, best = 0;

    for (int right = 0; right < n; ++right) {
        while (tmax > hmax && a[qmax[tmax - 1]] <= a[right]) --tmax;
        qmax[tmax++] = right;
        while (tmin > hmin && a[qmin[tmin - 1]] >= a[right]) --tmin;
        qmin[tmin++] = right;

        while (a[qmax[hmax]] - a[qmin[hmin]] > t) {
            ++left;
            if (qmax[hmax] < left) ++hmax;
            if (qmin[hmin] < left) ++hmin;
        }
        if (right - left + 1 > best) best = right - left + 1;
    }
    printf("%d\n", best);
    return 0;
}
