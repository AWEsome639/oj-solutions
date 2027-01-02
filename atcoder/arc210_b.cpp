#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char ibuf[1 << 25];
static size_t ilen = 0, iptr = 0;
static inline int gc() {
    if (iptr >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); iptr = 0; if (!ilen) return -1; }
    return ibuf[iptr++];
}
static inline ll readLL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sg;
}

int main() {
    ll N = readLL(), M = readLL();
    int Q = (int)readLL();
    vector<ll> A(N), B(M);
    for (ll i = 0; i < N; i++) A[i] = readLL();
    for (ll i = 0; i < M; i++) B[i] = readLL();
    vector<int> qt(Q), qi(Q);
    vector<ll> qx(Q);
    for (int q = 0; q < Q; q++) { qt[q] = (int)readLL(); qi[q] = (int)readLL(); qx[q] = readLL(); }

    vector<ll> vals;
    vals.reserve(N + M + Q);
    for (ll v : A) vals.push_back(v);
    for (ll v : B) vals.push_back(v);
    for (int q = 0; q < Q; q++) vals.push_back(qx[q]);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();

    vector<ll> cnt(V + 1, 0), sm(V + 1, 0);
    auto upd = [&](int p, ll dc, ll ds) { for (int i = p; i <= V; i += i & -i) { cnt[i] += dc; sm[i] += ds; } };
    auto idx = [&](ll v) { return int(lower_bound(vals.begin(), vals.end(), v) - vals.begin()) + 1; };

    for (ll v : A) upd(idx(v), 1, v);
    for (ll v : B) upd(idx(v), 1, v);
    ll total = 0;
    for (ll v : A) total += v;
    for (ll v : B) total += v;

    ll K = N / 2, tot = N + M;
    int highpw = 1;
    while ((highpw << 1) <= V) highpw <<= 1;

    auto sumSmall = [&](ll k) -> ll {
        ll res = 0, rem = k;
        int p = 0;
        for (int pw = highpw; pw; pw >>= 1) {
            int nx = p + pw;
            if (nx <= V && cnt[nx] <= rem) { p = nx; rem -= cnt[nx]; res += sm[nx]; }
        }
        if (rem > 0) res += rem * vals[p];
        return res;
    };

    string out;
    out.reserve((size_t)Q * 20);
    for (int q = 0; q < Q; q++) {
        ll old;
        if (qt[q] == 1) { old = A[qi[q] - 1]; A[qi[q] - 1] = qx[q]; }
        else { old = B[qi[q] - 1]; B[qi[q] - 1] = qx[q]; }
        upd(idx(old), -1, -old);
        upd(idx(qx[q]), 1, qx[q]);
        total += qx[q] - old;
        ll ans = sumSmall(K) + (total - sumSmall(tot - K));
        out += to_string(ans);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
