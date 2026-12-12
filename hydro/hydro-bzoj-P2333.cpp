#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static bool readInt(int &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(x * sgn);
    return true;
}
static int readOp() {
    int c = gc();
    while (c != -1 && c != 'U' && c != 'A' && c != 'F') c = gc();
    if (c == -1) return -1;
    if (c == 'U') return 0;
    int d = gc();
    if (c == 'A') {
        if (d == '1') return 1;
        if (d == '2') return 2;
        return 3;
    } else {
        if (d == '1') return 4;
        if (d == '2') return 5;
        return 6;
    }
}

int n, Q, tot;
vector<int> dsu, sz, curN, ch0, ch1, posi, Lr, Rr;
vector<ll> a;
vector<int> opT, opX, opY, opN;
ll gadd = 0;

int findr(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}

// segment tree: range add, range max
vector<ll> mx, lz;
void build(int p, int l, int r, vector<ll> &base) {
    if (l == r) { mx[p] = base[l]; return; }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, base);
    build(p << 1 | 1, mid + 1, r, base);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}
void applyAdd(int p, ll v) { mx[p] += v; lz[p] += v; }
void pushDown(int p) {
    if (lz[p]) {
        applyAdd(p << 1, lz[p]);
        applyAdd(p << 1 | 1, lz[p]);
        lz[p] = 0;
    }
}
void rangeAdd(int p, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { applyAdd(p, v); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(p << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(p << 1 | 1, mid + 1, r, ql, qr, v);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}
ll rangeMax(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[p];
    pushDown(p);
    int mid = (l + r) >> 1;
    ll res = LLONG_MIN;
    if (ql <= mid) res = max(res, rangeMax(p << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, rangeMax(p << 1 | 1, mid + 1, r, ql, qr));
    return res;
}

int main() {
    if (!readInt(n)) return 0;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { int tv = 0; readInt(tv); a[i] = tv; }
    if (!readInt(Q)) {
        fflush(stdout);
        return 0;
    }

    int maxNode = n + Q + 5;
    dsu.resize(n + 1);
    sz.assign(n + 1, 1);
    curN.resize(n + 1);
    ch0.assign(maxNode, 0);
    ch1.assign(maxNode, 0);
    for (int i = 1; i <= n; i++) { dsu[i] = i; curN[i] = i; }
    tot = n;

    opT.assign(Q, 0); opX.assign(Q, 0); opY.assign(Q, 0); opN.assign(Q, 0);

    for (int i = 0; i < Q; i++) {
        int t = readOp();
        opT[i] = t;
        if (t == 0) {
            int x, y;
            readInt(x); readInt(y);
            opX[i] = x; opY[i] = y;
            int rx = findr(x), ry = findr(y);
            if (rx != ry) {
                if (sz[rx] < sz[ry]) swap(rx, ry);
                tot++;
                ch0[tot] = curN[rx];
                ch1[tot] = curN[ry];
                dsu[ry] = rx;
                sz[rx] += sz[ry];
                curN[rx] = tot;
            }
        } else if (t == 1 || t == 4) {
            int x, v = 0;
            readInt(x);
            if (t == 1) readInt(v);
            opX[i] = x; opY[i] = v;
        } else if (t == 2 || t == 5) {
            int x, v = 0;
            readInt(x);
            if (t == 2) readInt(v);
            opX[i] = x; opY[i] = v;
            opN[i] = curN[findr(x)];
        } else if (t == 3) {
            int v;
            readInt(v);
            opY[i] = v;
        }
    }

    // iterate leaves of the reconstruction forest, assigning contiguous ranges
    posi.assign(n + 1, 0);
    Lr.assign(tot + 1, 0);
    Rr.assign(tot + 1, 0);
    vector<int> roots;
    {
        vector<char> isChild(tot + 1, 0);
        for (int u = n + 1; u <= tot; u++) {
            if (ch0[u]) isChild[ch0[u]] = 1;
            if (ch1[u]) isChild[ch1[u]] = 1;
        }
        for (int u = 1; u <= tot; u++) if (!isChild[u]) roots.push_back(u);
    }
    int leafCnt = 0;
    {
        vector<int> stk;
        // iterative post-order to fill Lr/Rr as min/max leaf index
        for (size_t ri = 0; ri < roots.size(); ri++) {
            int rt = roots[ri];
            stk.clear();
            stk.push_back(rt);
            vector<int> order;
            while (!stk.empty()) {
                int u = stk.back(); stk.pop_back();
                order.push_back(u);
                if (u > n) {
                    stk.push_back(ch0[u]);
                    stk.push_back(ch1[u]);
                }
            }
            // process in reverse: children before parents; assign leaf positions as first-visit order
            for (int k = (int)order.size() - 1; k >= 0; k--) {
                int u = order[k];
                if (u <= n) {
                    posi[u] = ++leafCnt;
                    Lr[u] = posi[u];
                    Rr[u] = posi[u];
                } else {
                    int c0 = ch0[u], c1 = ch1[u];
                    Lr[u] = min(Lr[c0], Lr[c1]);
                    Rr[u] = max(Rr[c0], Rr[c1]);
                }
            }
        }
    }

    vector<ll> base(n + 1, 0);
    for (int i = 1; i <= n; i++) base[posi[i]] = a[i];
    mx.assign(4 * (n + 2) + 10, LLONG_MIN);
    lz.assign(4 * (n + 2) + 10, 0);
    if (n >= 1) build(1, 1, n, base);

    string out;
    out.reserve(Q * 12 / 2);
    char tmp[32];
    for (int i = 0; i < Q; i++) {
        int t = opT[i];
        if (t == 0) continue;
        if (t == 1) {
            rangeAdd(1, 1, n, posi[opX[i]], posi[opX[i]], (ll)opY[i]);
        } else if (t == 2) {
            int u = opN[i];
            rangeAdd(1, 1, n, Lr[u], Rr[u], (ll)opY[i]);
        } else if (t == 3) {
            gadd += opY[i];
        } else if (t == 4) {
            ll v = rangeMax(1, 1, n, posi[opX[i]], posi[opX[i]]) + gadd;
            int len = snprintf(tmp, sizeof(tmp), "%lld\n", v);
            out.append(tmp, len);
        } else if (t == 5) {
            int u = opN[i];
            ll v = rangeMax(1, 1, n, Lr[u], Rr[u]) + gadd;
            int len = snprintf(tmp, sizeof(tmp), "%lld\n", v);
            out.append(tmp, len);
        } else {
            ll v = rangeMax(1, 1, n, 1, n) + gadd;
            int len = snprintf(tmp, sizeof(tmp), "%lld\n", v);
            out.append(tmp, len);
        }
        if (out.size() > (1u << 20)) {
            fwrite(out.data(), 1, out.size(), stdout);
            out.clear();
        }
    }
    if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    fflush(stdout);
    return 0;
}
