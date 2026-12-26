#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static int readInt() {
    char c;
    do {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
            ipos = 0;
            if (ilen == 0) return -1;
        }
        c = ibuf[ipos++];
    } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
            ipos = 0;
            if (ilen == 0) break;
        }
        c = ibuf[ipos++];
    }
    return x * sign;
}

static int bit[30005];
static int n;
static void add(int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
static int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }

struct Query { int l, r, k, idx; };
static bool qcmp(const Query& a, const Query& b) { return a.k > b.k; }

int main() {
    n = readInt();
    if (n < 0) return 0;
    vector<pair<int, int> > elems(n);
    for (int i = 0; i < n; i++) {
        int v = readInt();
        elems[i] = make_pair(v, i + 1);
    }
    sort(elems.begin(), elems.end(), greater<pair<int, int> >());
    int q = readInt();
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        qs[i].l = readInt();
        qs[i].r = readInt();
        qs[i].k = readInt();
        qs[i].idx = i;
    }
    sort(qs.begin(), qs.end(), qcmp);
    vector<int> ans(q);
    int p = 0;
    for (int qi = 0; qi < q; qi++) {
        while (p < n && elems[p].first > qs[qi].k) {
            add(elems[p].second, 1);
            p++;
        }
        ans[qs[qi].idx] = sum(qs[qi].r) - sum(qs[qi].l - 1);
    }
    string out;
    out.reserve((size_t)q * 7);
    for (int i = 0; i < q; i++) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
