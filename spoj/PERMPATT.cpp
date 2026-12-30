#include <cstdio>
#include <cstring>

static int P[100005];
static int pm[100005];
static int sm[100005];
static int seg[262144];
static int SZ;
static const int INFV = 1000000000;

static void init(int n) {
    SZ = 1;
    while (SZ < n) SZ <<= 1;
    for (int i = 0; i < 2 * SZ; i++) seg[i] = INFV;
}

static void upd(int pos, int val) {
    int i = SZ + pos - 1;
    if (seg[i] <= val) return;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        int nv = seg[2 * i] < seg[2 * i + 1] ? seg[2 * i] : seg[2 * i + 1];
        if (seg[i] == nv) break;
        seg[i] = nv;
    }
}

static int qmin(int l, int r) {
    if (l > r) return INFV;
    int res = INFV;
    l += SZ - 1; r += SZ - 1;
    while (l <= r) {
        if (l & 1) { if (seg[l] < res) res = seg[l]; l++; }
        if (!(r & 1)) { if (seg[r] < res) res = seg[r]; r--; }
        l >>= 1; r >>= 1;
    }
    return res;
}

static char buf[1 << 25];
static int bpos = 0, blen = 0;

static int rd() {
    int c;
    while (true) {
        if (bpos >= blen) {
            blen = (int)fread(buf, 1, sizeof(buf), stdin);
            bpos = 0;
            if (blen <= 0) return -1;
        }
        c = buf[bpos++];
        if (c > ' ') break;
    }
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        if (bpos >= blen) {
            blen = (int)fread(buf, 1, sizeof(buf), stdin);
            bpos = 0;
            if (blen <= 0) { c = ' '; break; }
        }
        c = buf[bpos++];
    }
    return x;
}

int main() {
    int t = rd();
    char out[8];
    while (t-- > 0) {
        int n = rd();
        if (n <= 0) break;
        for (int i = 1; i <= n; i++) P[i] = rd();
        pm[1] = INFV;
        for (int i = 2; i <= n; i++) pm[i] = pm[i - 1] < P[i - 1] ? pm[i - 1] : P[i - 1];
        sm[n] = 0;
        for (int i = n - 1; i >= 1; i--) sm[i] = sm[i + 1] > P[i + 1] ? sm[i + 1] : P[i + 1];
        init(n);
        bool ok = false;
        for (int i3 = 2; i3 <= n - 1 && !ok; i3++) {
            int i2 = i3 - 1;
            upd(P[i2], pm[i2]);
            int v = P[i3];
            int hi = sm[i3];
            if (hi <= v) continue;
            if (hi > n) hi = n;
            int m = qmin(v + 1, hi);
            if (m < v) ok = true;
        }
        int len = 0;
        if (ok) { out[len++] = 'y'; out[len++] = 'e'; out[len++] = 's'; }
        else { out[len++] = 'n'; out[len++] = 'o'; }
        out[len++] = '\n';
        fwrite(out, 1, len, stdout);
    }
    return 0;
}
