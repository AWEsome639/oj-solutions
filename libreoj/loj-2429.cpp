#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;

static const int VMAX = 1000000;

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    static int a[1000005];
    static int cnt[VMAX + 1];
    for (int i = 0; i < n; ++i) {
        a[i] = readInt();
        ++cnt[a[i]];
    }
    static int beg[VMAX + 2];
    beg[0] = 0;
    for (int v = 1; v <= VMAX; ++v) beg[v] = beg[v - 1] + cnt[v - 1];
    static int pos[1000005];
    static int cur[VMAX + 1];
    for (int v = 0; v <= VMAX; ++v) cur[v] = beg[v];
    for (int i = 0; i < n; ++i) pos[cur[a[i]]++] = i;

    int q = readInt();
    for (int qi = 0; qi < q; ++qi) {
        int m = readInt();
        int at = -1;
        bool ok = true;
        for (int j = 0; j < m; ++j) {
            int x = readInt();
            if (!ok) continue;   /* the rest of this query must still be consumed */
            int lo = beg[x], hi = beg[x] + cnt[x] - 1;
            int found = -1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if (pos[mid] > at) { found = pos[mid]; hi = mid - 1; }
                else lo = mid + 1;
            }
            if (found < 0) ok = false;
            else at = found;
        }
        puts(ok ? "TAK" : "NIE");
    }
    return 0;
}
