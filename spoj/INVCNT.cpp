#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
static const int IBUF_SIZE = 1 << 16;
static char ibuf[IBUF_SIZE];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, IBUF_SIZE, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

// reads the next integer, skipping any whitespace (blank lines included)
static bool readInt(long long &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}

// ---------- merge sort counting inversions ----------
static long long mergeCount(vector<int> &a, vector<int> &buf, int l, int r) {
    if (r - l <= 1) return 0;
    int m = l + ((r - l) >> 1);
    long long res = mergeCount(a, buf, l, m) + mergeCount(a, buf, m, r);

    int i = l, j = m, k = l;
    while (i < m && j < r) {
        // keep stable order: equal values are not inversions
        if (a[i] <= a[j]) {
            buf[k++] = a[i++];
        } else {
            buf[k++] = a[j++];
            res += (long long)(m - i); // all remaining left-half items are greater
        }
    }
    while (i < m) buf[k++] = a[i++];
    while (j < r) buf[k++] = a[j++];
    for (int p = l; p < r; ++p) a[p] = buf[p];
    return res;
}

int main() {
    long long t;
    if (!readInt(t)) return 0;

    vector<int> a, buf;
    string out;
    out.reserve(1 << 16);

    while (t-- > 0) {
        long long n;
        if (!readInt(n)) break;
        a.assign((size_t)n, 0);
        buf.assign((size_t)n, 0);
        for (long long i = 0; i < n; ++i) {
            long long v;
            readInt(v);
            a[(size_t)i] = (int)v;
        }

        long long ans = 0;
        if (n > 1) ans = mergeCount(a, buf, 0, (int)n);

        out += to_string(ans);
        out += '\n';
        if (out.size() >= (1u << 15)) { fwrite(out.data(), 1, out.size(), stdout); out.clear(); }
    }
    if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
