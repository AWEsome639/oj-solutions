#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static long long readLong() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

int main() {
    int n = (int)readLong();
    if (n < 0) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = (int)readLong();
    int segN = 1;
    while (segN < n) segN <<= 1;
    vector<vector<int> > tree(2 * segN);
    for (int i = 0; i < n; i++) tree[segN + i].push_back(a[i]);
    for (int i = segN - 1; i >= 1; i--) {
        const vector<int>& L = tree[i << 1];
        const vector<int>& R = tree[i << 1 | 1];
        tree[i].resize(L.size() + R.size());
        merge(L.begin(), L.end(), R.begin(), R.end(), tree[i].begin());
    }
    int q = (int)readLong();
    long long last = 0;
    string out;
    out.reserve((size_t)q * 7);
    for (int qi = 0; qi < q; qi++) {
        long long a1 = readLong(), b1 = readLong(), c1 = readLong();
        long long i = a1 ^ last;
        long long j = b1 ^ last;
        long long k = c1 ^ last;
        if (i < 1) i = 1;
        if (j > n) j = n;
        long long ans = 0;
        if (i <= j) {
            int l = (int)i - 1 + segN;
            int r = (int)j - 1 + segN;
            while (l <= r) {
                if (l & 1) {
                    ans += (long long)(tree[l].end() - upper_bound(tree[l].begin(), tree[l].end(), (int)k));
                    l++;
                }
                if (!(r & 1)) {
                    ans += (long long)(tree[r].end() - upper_bound(tree[r].begin(), tree[r].end(), (int)k));
                    r--;
                }
                l >>= 1;
                r >>= 1;
            }
        }
        last = ans;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
