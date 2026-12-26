#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static long long readLong() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1000000001LL;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1000000001LL; } } while (c <= ' ' && c != '-');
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

static vector<int> lc, rc, cnt;
static int nodes = 0;
static int insertNode(int prev, int l, int r, int pos) {
    int cur = ++nodes;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + 1;
    if (l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) lc[cur] = insertNode(lc[prev], l, mid, pos);
        else rc[cur] = insertNode(rc[prev], mid + 1, r, pos);
    }
    return cur;
}

int main() {
    int n = (int)readLong();
    int m = (int)readLong();
    if (n < 0) return 0;
    vector<long long> a(n + 1);
    vector<long long> vals;
    vals.reserve(n);
    for (int i = 1; i <= n; i++) {
        a[i] = readLong();
        vals.push_back(a[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();
    int maxNodes = n * 20 + 5;
    lc.assign(maxNodes, 0);
    rc.assign(maxNodes, 0);
    cnt.assign(maxNodes, 0);
    vector<int> root(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int pos = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        root[i] = insertNode(root[i - 1], 1, K, pos);
    }
    string out;
    out.reserve((size_t)m * 8);
    for (int qi = 0; qi < m; qi++) {
        int i = (int)readLong(), j = (int)readLong(), k = (int)readLong();
        int ru = root[j], rl = root[i - 1];
        int lo = 1, hi = K;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int leftCount = cnt[lc[ru]] - cnt[lc[rl]];
            if (k <= leftCount) {
                ru = lc[ru]; rl = lc[rl]; hi = mid;
            } else {
                k -= leftCount;
                ru = rc[ru]; rl = rc[rl]; lo = mid + 1;
            }
        }
        out += to_string(vals[lo - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
