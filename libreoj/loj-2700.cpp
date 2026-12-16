#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c; do { c = gc(); } while (c <= ' ' && c != EOF);
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    vector<int> v(n + 1), head(n + 1, -1), nxts(n + 1, -1);
    int root = 0;
    for (int i = 1; i <= n; i++) {
        int p = readInt(), z = readInt();
        v[i] = z;
        if (p == i) root = i;
        else { nxts[i] = head[p]; head[p] = i; }
    }
    if (v[root] == 0) v[root] = n;
    vector<char> used(n + 1, 0);
    for (int i = 1; i <= n; i++) if (v[i] > 0) used[v[i]] = 1;
    vector<int> mx(n + 1, 0);
    for (int i = 1; i <= n; i++) mx[i] = used[i] ? mx[i - 1] : i;

    vector<int> cap(n + 1, 0), headCap(n + 1, -1), nextCap(n + 1, -1), cntCap(n + 1, 0);
    vector<int> q(n + 1);
    int qh = 0, qt = 0;
    q[qt++] = root;
    while (qh < qt) {
        int u = q[qh++];
        int up = (v[u] > 0) ? v[u] : cap[u];
        for (int c = head[u]; c != -1; c = nxts[c]) {
            if (v[c] == 0) {
                cap[c] = mx[up - 1];
                nextCap[c] = headCap[cap[c]];
                headCap[cap[c]] = c;
                cntCap[cap[c]]++;
            }
            q[qt++] = c;
        }
    }
    int tmp = 0;
    for (int i = 1; i <= n; i++) {
        if (!used[i]) tmp++;
        if (cntCap[i] && tmp == 1) v[headCap[i]] = i;
        tmp -= cntCap[i];
    }
    string out;
    out.reserve((size_t)n * 8 + 16);
    for (int i = 1; i <= n; i++) {
        int val = v[i];
        char buf[16]; int l = 0;
        if (val == 0) buf[l++] = '0';
        while (val > 0) { buf[l++] = char('0' + val % 10); val /= 10; }
        while (l--) out.push_back(buf[l]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
