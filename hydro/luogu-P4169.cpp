#include <bits/stdc++.h>

/* Problem: dynamic insert points, query min Manhattan distance to any inserted point.
   Offline solution: CDQ divide and conquer on time + Fenwick tree for prefix maximum,
   repeated for the four coordinate-sign combinations. */

static const int MAXN = 600005;
static const int NEGV = -1073741824;
static const int BIGV = 1073741824;

int n, m, N;
int ox[MAXN], oy[MAXN];
int cx[MAXN], cy[MAXN];
int rk[MAXN], ork[MAXN];
int typ[MAXN];   /* 0 = inserted point, 1 = query */
int qid[MAXN];
int bufA[MAXN], bufB[MAXN];
int fwVal[MAXN], fwVer[MAXN];
int curVer;
int C;
int ansq[MAXN];
int numQ;
int ys[MAXN];
int preQ[MAXN + 1];

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static int gc(void) {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return (int)(v * s);
}

/* For every query at position j, consider points at position i < j with
   cx[i] <= cx[j] and cy[i] <= cy[j], maximize cx[i] + cy[i]. */
void cdq(int l, int r) {
    if (l >= r) { bufA[l] = l; return; }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    int nq = preQ[r + 1] - preQ[mid + 1];
    int np = (mid - l + 1) - (preQ[mid + 1] - preQ[l]);

    if (nq > 0 && np > 0) {
        ++curVer;
        int i = l;
        for (int j = mid + 1; j <= r; ++j) {
            int je = bufA[j];
            if (typ[je] != 1) continue;
            int jx = cx[je];
            while (i <= mid && cx[bufA[i]] <= jx) {
                int ie = bufA[i];
                if (typ[ie] == 0) {
                    int v = cx[ie] + cy[ie];
                    for (int p = rk[ie]; p <= C; p += p & (-p)) {
                        if (fwVer[p] != curVer) { fwVer[p] = curVer; fwVal[p] = v; }
                        else if (fwVal[p] < v) fwVal[p] = v;
                    }
                }
                ++i;
            }
            int bv = NEGV;
            for (int p = rk[je]; p > 0; p -= p & (-p)) {
                if (fwVer[p] == curVer && fwVal[p] > bv) bv = fwVal[p];
            }
            if (bv > NEGV / 2) {
                int cand = cx[je] + cy[je] - bv;
                if (cand < ansq[qid[je]]) ansq[qid[je]] = cand;
            }
        }
    }

    int a = l, b = mid + 1, k = l;
    while (a <= mid && b <= r) {
        if (cx[bufA[a]] <= cx[bufA[b]]) bufB[k++] = bufA[a++];
        else bufB[k++] = bufA[b++];
    }
    while (a <= mid) bufB[k++] = bufA[a++];
    while (b <= r) bufB[k++] = bufA[b++];
    for (int t = l; t <= r; ++t) bufA[t] = bufB[t];
}

int main(void) {
    n = readInt();
    m = readInt();
    N = n + m;

    for (int i = 0; i < n; ++i) {
        ox[i] = readInt();
        oy[i] = readInt();
        typ[i] = 0;
        qid[i] = -1;
    }
    numQ = 0;
    for (int i = 0; i < m; ++i) {
        int t = readInt();
        int x = readInt();
        int y = readInt();
        int idx = n + i;
        ox[idx] = x;
        oy[idx] = y;
        if (t == 1) {
            typ[idx] = 0;
            qid[idx] = -1;
        } else {
            typ[idx] = 1;
            qid[idx] = numQ;
            ansq[numQ] = BIGV;
            ++numQ;
        }
    }

    preQ[0] = 0;
    for (int i = 0; i < N; ++i) preQ[i + 1] = preQ[i] + (typ[i] == 1 ? 1 : 0);

    for (int i = 0; i < N; ++i) ys[i] = oy[i];
    std::sort(ys, ys + N);
    C = (int)(std::unique(ys, ys + N) - ys);
    for (int i = 0; i < N; ++i) {
        ork[i] = (int)(std::lower_bound(ys, ys + C, oy[i]) - ys) + 1;
    }

    for (int pass = 0; pass < 4; ++pass) {
        int sx = (pass & 1) ? -1 : 1;
        int sy = (pass & 2) ? -1 : 1;
        for (int i = 0; i < N; ++i) {
            cx[i] = sx * ox[i];
            cy[i] = sy * oy[i];
            rk[i] = (sy > 0) ? ork[i] : (C + 1 - ork[i]);
        }
        curVer = 0;
        for (int i = 1; i <= C; ++i) { fwVer[i] = 0; fwVal[i] = NEGV; }
        cdq(0, N - 1);
    }

    std::string out;
    out.reserve((size_t)numQ * 8 + 8);
    for (int i = 0; i < numQ; ++i) {
        int v = ansq[i];
        char tmp[16];
        int tl = 0;
        if (v == 0) tmp[tl++] = '0';
        while (v > 0) { tmp[tl++] = (char)('0' + v % 10); v /= 10; }
        while (tl > 0) out.push_back(tmp[--tl]);
        out.push_back('\n');
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
