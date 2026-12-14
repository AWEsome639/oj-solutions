#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int BUFSIZE = 1 << 20;
static char inbuf[BUFSIZE];
static int inpos = 0, inlen = 0;
static inline int gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSIZE, stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return inbuf[inpos++];
}
static inline bool readInt(int &out) {
    int c;
    do { c = gc(); if (c == -1) return false; } while (c <= ' ');
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v * sgn;
    return true;
}
static inline bool readLL(ll &out) {
    int c;
    do { c = gc(); if (c == -1) return false; } while (c <= ' ');
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v * sgn;
    return true;
}

vector<ll> olddp, ndp, w_;
int mmax_;

void solve(int ql, int qr, int optL, int optR, const vector<int>& idx) {
    if (ql > qr) return;
    int qm = (ql + qr) >> 1;
    int L = optL > qm - mmax_ ? optL : qm - mmax_;
    int R = optR < qm ? optR : qm;
    ll best = LLONG_MIN;
    int bestJ = L;
    for (int j = L; j <= R; j++) {
        ll val = olddp[idx[j]] + w_[qm - j];
        if (val > best) { best = val; bestJ = j; }
    }
    if (best > ndp[idx[qm]]) ndp[idx[qm]] = best;
    solve(ql, qm - 1, optL, bestJ, idx);
    solve(qm + 1, qr, bestJ, optR, idx);
}

int main() {
    int N, K;
    if (!readInt(N)) return 0;
    readInt(K);
    vector<vector<ll> > vals(301);
    for (int i = 0; i < N; i++) {
        int ci; ll vi;
        readInt(ci); readLL(vi);
        vals[ci].push_back(vi);
    }
    olddp.assign(K + 1, 0);
    for (int c = 1; c <= 300 && c <= K; c++) {
        if (vals[c].empty()) continue;
        sort(vals[c].begin(), vals[c].end(), greater<ll>());
        int keep = (int)vals[c].size();
        if (keep > K / c) keep = K / c;
        w_.assign(keep + 1, 0);
        for (int k = 1; k <= keep; k++) w_[k] = w_[k - 1] + vals[c][k - 1];
        mmax_ = keep;
        ndp = olddp;
        vector<int> idx;
        for (int r = 0; r < c && r <= K; r++) {
            idx.clear();
            for (int cap = r; cap <= K; cap += c) idx.push_back(cap);
            if (idx.empty()) continue;
            solve(0, (int)idx.size() - 1, 0, (int)idx.size() - 1, idx);
        }
        olddp.swap(ndp);
    }
    string out;
    char buf[32];
    for (int i = 1; i <= K; i++) {
        int len = snprintf(buf, sizeof(buf), "%lld%c", olddp[i], i == K ? '\n' : ' ');
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
