#include <bits/stdc++.h>
using namespace std;

/* Fast input reader */
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)ibuf[ipos++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)(v * sign);
    return true;
}

/* Information of each run-length block */
static int bid[100005];     /* block id of position i */
static int bstart[100005];  /* first position of block */
static int bend[100005];    /* last position of block */
static int bcnt[100005];    /* length of block */
static int lg2t[100005];    /* floor(log2(x)) */

int main() {
    static char obuf[1 << 20];
    size_t opos = 0;

    int n, q;
    while (readInt(n)) {
        if (n == 0) break;
        readInt(q);

        /* Build blocks of equal consecutive values */
        int m = 0;
        int prev = 0;
        for (int i = 1; i <= n; i++) {
            int v;
            readInt(v);
            if (i == 1 || v != prev) {
                m++;
                bstart[m] = i;
                bcnt[m] = 1;
                if (m > 1) bend[m - 1] = i - 1;
            } else {
                bcnt[m]++;
            }
            bid[i] = m;
            prev = v;
        }
        bend[m] = n;

        /* Sparse table over block frequencies */
        int K = 1;
        while ((1 << K) <= m) K++;
        vector<vector<int>> st(K);
        st[0].assign(m + 1, 0);
        for (int b = 1; b <= m; b++) st[0][b] = bcnt[b];
        for (int k = 1; k < K; k++) {
            int len = m - (1 << k) + 1;
            int half = 1 << (k - 1);
            st[k].assign(m + 1, 0);
            for (int b = 1; b <= len; b++) {
                int a1 = st[k - 1][b];
                int a2 = st[k - 1][b + half];
                st[k][b] = a1 > a2 ? a1 : a2;
            }
        }

        lg2t[1] = 0;
        for (int i = 2; i <= m + 1; i++) lg2t[i] = lg2t[i >> 1] + 1;

        for (int qi = 0; qi < q; qi++) {
            int l, r;
            readInt(l);
            readInt(r);
            int bl = bid[l];
            int br = bid[r];
            int ans;
            if (bl == br) {
                ans = r - l + 1;
            } else {
                ans = bend[bl] - l + 1;
                int rightPart = r - bstart[br] + 1;
                if (rightPart > ans) ans = rightPart;
                /*
                 * Blocks bl+1 .. br-1 are fully covered,
                 * query their maximum frequency.
                 */
                int len = br - bl - 1;
                if (len > 0) {
                    int k = lg2t[len];
                    int v1 = st[k][bl + 1];
                    int v2 = st[k][br - (1 << k)];
                    if (v2 > v1) v1 = v2;
                    if (v1 > ans) ans = v1;
                }
            }
            char tmp[12];
            int t = 0;
            if (ans == 0) tmp[t++] = '0';
            while (ans > 0) {
                tmp[t++] = (char)('0' + ans % 10);
                ans /= 10;
            }
            while (t > 0) {
                if (opos == sizeof(obuf)) {
                    fwrite(obuf, 1, opos, stdout);
                    opos = 0;
                }
                obuf[opos++] = tmp[--t];
            }
            if (opos == sizeof(obuf)) {
                fwrite(obuf, 1, opos, stdout);
                opos = 0;
            }
            obuf[opos++] = '\n';
        }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
