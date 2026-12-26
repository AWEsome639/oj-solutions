#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

int main() {
    int n = readInt();
    int m = readInt();
    if (n < 0) return 0;
    vector<vector<int> > sec(n + 1);
    for (int i = 1; i <= m; i++) {
        int o = readInt();
        sec[o].push_back(i);
    }
    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) p[i] = readInt();
    int k = readInt();
    vector<int> L(k + 1), R(k + 1), A(k + 1);
    for (int t = 1; t <= k; t++) {
        L[t] = readInt();
        R[t] = readInt();
        A[t] = readInt();
    }
    vector<long long> bit(m + 2, 0);
    auto bitAdd = [&](int idx, long long v) {
        for (int i = idx; i <= m; i += i & -i) bit[i] += v;
    };
    auto rangeAdd = [&](int l, int r, long long v) {
        if (l > r) {
            bitAdd(l, v);
            if (r + 1 <= m) bitAdd(r + 1, -v);
        } else {
            bitAdd(l, v);
            if (r + 1 <= m) bitAdd(r + 1, -v);
        }
    };
    auto applyShower = [&](int t) {
        int l = L[t], r = R[t];
        long long a = A[t];
        if (l <= r) {
            bitAdd(l, a);
            if (r + 1 <= m) bitAdd(r + 1, -a);
        } else {
            bitAdd(l, a);
            bitAdd(1, a);
            if (r + 1 <= m) bitAdd(r + 1, -a);
        }
    };
    auto pointQuery = [&](int pos) {
        long long s = 0;
        for (int i = pos; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    vector<int> lo(n + 1, 1), hi(n + 1, k + 1);
    vector<int> head(k + 2, -1), nxt(n + 1, -1);
    while (true) {
        bool any = false;
        int maxMid = 0;
        for (int i = 0; i <= k + 1; i++) head[i] = -1;
        for (int i = 1; i <= n; i++) {
            if (lo[i] < hi[i]) {
                any = true;
                int mid = (lo[i] + hi[i]) >> 1;
                nxt[i] = head[mid];
                head[mid] = i;
                if (mid > maxMid) maxMid = mid;
            }
        }
        if (!any) break;
        for (int i = 0; i <= m + 1; i++) bit[i] = 0;
        for (int t = 1; t <= maxMid; t++) {
            applyShower(t);
            for (int i = head[t]; i != -1; i = nxt[i]) {
                long long s = 0;
                const vector<int>& v = sec[i];
                for (size_t j = 0; j < v.size(); j++) {
                    s += pointQuery(v[j]);
                    if (s >= p[i]) break;
                }
                if (s >= p[i]) hi[i] = t;
                else lo[i] = t + 1;
            }
        }
    }
    string out;
    out.reserve((size_t)n * 8);
    for (int i = 1; i <= n; i++) {
        if (lo[i] <= k) { out += to_string(lo[i]); out.push_back('\n'); }
        else { out += "NIE\n"; }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
