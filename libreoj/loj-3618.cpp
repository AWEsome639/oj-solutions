#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static int GN, GM;
static int ql[MAXN], qr[MAXN];
static int a[MAXN], tmpCnt[MAXN];
static int F[19][MAXN];
static int log2tab[MAXN];
static int nexNode[MAXN], preNode[MAXN], idVal[MAXN];
static vector<int> quAt[MAXN];
static long long answerArr[MAXN];

static char inbuf[1 << 23];
static int inIdx = 0, inSize = 0;
static inline char getChar() {
    if (inIdx >= inSize) {
        inSize = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inIdx = 0;
        if (inSize <= 0) return 0;
    }
    return inbuf[inIdx++];
}
static int readInt() {
    char c;
    do { c = getChar(); } while (c <= ' ' && c);
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getChar(); }
    return x;
}
static char outbuf[1 << 23];
static int outIdx = 0;
static void flushOut() { if (outIdx) { fwrite(outbuf, 1, outIdx, stdout); outIdx = 0; } }
static inline void writeLL(long long x) {
    if (outIdx + 24 > (int)sizeof(outbuf)) flushOut();
    char tmp[24]; int n = 0;
    if (x == 0) tmp[n++] = '0';
    else {
        while (x > 0) { tmp[n++] = (char)('0' + (int)(x % 10)); x /= 10; }
        for (int i = 0; i < n / 2; i++) swap(tmp[i], tmp[n - 1 - i]);
    }
    for (int i = 0; i < n; i++) outbuf[outIdx++] = tmp[i];
    outbuf[outIdx++] = '\n';
}

static inline int askMax(int l, int r) {
    int k = log2tab[r - l + 1];
    int v1 = F[k][l], v2 = F[k][r - (1 << k) + 1];
    return v1 > v2 ? v1 : v2;
}

struct BIT {
    static const int SZ = MAXN;
    long long t[SZ];
    long long all;
    inline void add(int x, long long y) {
        for (; x <= GN; x += x & -x) t[x] += y;
    }
    inline long long query(int x) {
        long long s = all;
        for (; x > 0; x -= x & -x) s += t[x];
        return s;
    }
} bit;

static int localN;
static int baseL, baseR;

static inline void modifyPair(int l, int r, int v) {
    if (r == localN + 1) {
        bit.all += (long long)v * idVal[l];
        bit.add(askMax(l, localN) + 1, -(long long)v * idVal[l]);
        return;
    }
    if (!l) {
        bit.all += (long long)v * idVal[r];
        bit.add(askMax(1, r) + 1, -(long long)v * idVal[r]);
        return;
    }
    int d = askMax(l, r);
    bit.all += (long long)v * ((long long)idVal[l] + idVal[r]);
    long long dl = idVal[l];
    long long dr = idVal[r];
    long long absd = dl - dr;
    if (absd < 0) absd = -absd;
    bit.add(d + 1, (long long)v * (absd - dl - dr));
}

static void calc(int L, int R, int mid, int typ, vector<int> &nw) {
    int n = R - L + 1;
    localN = n;
    int tm = log2tab[n];
    for (int i = 1; i <= n; ++i) F[0][i] = 0;
    for (int i = L; i <= mid; ++i) F[0][a[i]] = i;
    for (int i = 1; i <= tm; ++i) {
        int step = 1 << (i - 1);
        int span = 1 << i;
        int *prev = F[i - 1];
        int *cur = F[i];
        int lim = n - span + 1;
        for (int j = 1; j <= lim; ++j) {
            int x = prev[j], y = prev[j + step];
            cur[j] = x > y ? x : y;
        }
    }
    for (int i = 1; i <= n; ++i) { idVal[i] = 0; nexNode[i] = 0; preNode[i] = 0; }
    for (int i = mid + 1; i <= R; ++i)
        idVal[a[i]] = typ ? i : -(L + R - i);
    idVal[n + 1] = n + 1;
    for (int i = mid + 1; i <= R; ++i) {
        int p = a[i] + 1;
        while (p <= n && !idVal[p]) ++p;
        nexNode[a[i]] = p;
        preNode[p] = a[i];
    }
    int p = 1;
    while (p <= n && !idVal[p]) ++p;
    nexNode[0] = p;
    preNode[p] = 0;
    bit.all = 0;
    for (int i = 0; i <= n; ++i) if (nexNode[i]) modifyPair(i, nexNode[i], 1);
    for (int i = mid + 1; i <= R; ++i) quAt[i].clear();
    for (size_t t = 0; t < nw.size(); ++t) {
        int id = nw[t];
        quAt[qr[id]].push_back(id);
    }
    for (int i = R; i > mid; --i) {
        vector<int> &vec = quAt[i];
        for (size_t t = 0; t < vec.size(); ++t) {
            int id = vec[t];
            answerArr[id] += bit.query(ql[id]);
        }
        int v = a[i];
        modifyPair(v, nexNode[v], -1);
        modifyPair(preNode[v], v, -1);
        modifyPair(preNode[v], nexNode[v], 1);
        nexNode[preNode[v]] = nexNode[v];
        preNode[nexNode[v]] = preNode[v];
    }
    modifyPair(0, n + 1, -1);
}

static void solve(int L, int R, vector<int> ve) {
    if (L == R) return;
    if (ve.empty()) return;
    int mid = (L + R) >> 1;
    vector<int> vl, vr, nw;
    vl.reserve(ve.size()); vr.reserve(ve.size()); nw.reserve(ve.size());
    for (size_t i = 0; i < ve.size(); ++i) {
        int id = ve[i];
        if (qr[id] <= mid) vl.push_back(id);
        else if (ql[id] > mid) vr.push_back(id);
        else nw.push_back(id);
    }
    vector<int>().swap(ve);
    if (!nw.empty()) {
        calc(L, R, mid, 1, nw);
        for (size_t i = 0; i < nw.size(); ++i) {
            int id = nw[i];
            int nl = L + R - qr[id];
            int nr = L + R - ql[id];
            ql[id] = nl; qr[id] = nr;
        }
        reverse(a + L, a + R + 1);
        calc(L, R, L + R - mid - 1, 0, nw);
        reverse(a + L, a + R + 1);
    }
    // compress ranks within each half
    for (int half = 0; half < 2; ++half) {
        int hl = half ? mid + 1 : L;
        int hr = half ? R : mid;
        int n = R - L + 1;
        for (int i = 0; i <= n; ++i) tmpCnt[i] = 0;
        for (int i = hl; i <= hr; ++i) ++tmpCnt[a[i]];
        for (int i = 1; i <= n; ++i) tmpCnt[i] += tmpCnt[i - 1];
        for (int i = hl; i <= hr; ++i) a[i] = tmpCnt[a[i]];
    }
    if (!vl.empty()) solve(L, mid, std::move(vl));
    if (!vr.empty()) solve(mid + 1, R, std::move(vr));
}

int main() {
    freopen("rrads.in", "r", stdin);
    freopen("rrads.out", "w", stdout);
    GN = readInt(); GM = readInt();
    for (int i = 1; i <= GN; ++i) a[i] = readInt();
    for (int i = 1; i <= GM; ++i) { ql[i] = readInt(); qr[i] = readInt(); }
    log2tab[1] = 0;
    for (int i = 2; i <= GN + 1; ++i) log2tab[i] = log2tab[i >> 1] + 1;
    vector<int> ve(GM);
    for (int i = 0; i < GM; ++i) ve[i] = i + 1;
    if (GN > 1) solve(1, GN, std::move(ve));
    for (int i = 1; i <= GM; ++i) writeLL(answerArr[i]);
    flushOut();
    return 0;
}
