#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (1LL << 62);
static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static long long readLong() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; } } while (c <= ' ' && c != '-');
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
    int m = (int)readLong();
    if (n <= 0) return 0;
    vector<ll> h(n + 1);
    for (int i = 1; i <= n; i++) h[i] = readLong();
    vector<int> eu(m), ev(m);
    vector<ll> ew(m);
    vector<vector<pair<int, int> > > adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u = (int)readLong(), v = (int)readLong();
        ll w = readLong();
        eu[i] = u; ev[i] = v; ew[i] = w;
        adj[u].push_back(make_pair(v, i));
        adj[v].push_back(make_pair(u, i));
    }
    if (n == 1) { printf("0\n0\n"); return 0; }
    auto dijkstra = [&](int src) {
        vector<ll> dist(n + 1, INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
        dist[src] = 0;
        pq.push(make_pair(0LL, src));
        while (!pq.empty()) {
            pair<ll, int> top = pq.top();
            pq.pop();
            ll d = top.first;
            int u = top.second;
            if (d != dist[u]) continue;
            for (size_t k = 0; k < adj[u].size(); k++) {
                int eid = adj[u][k].second;
                int v = adj[u][k].first;
                ll nd = d + ew[eid];
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push(make_pair(nd, v));
                }
            }
        }
        return dist;
    };
    vector<ll> distS = dijkstra(1);
    vector<ll> distT = dijkstra(n);
    ll D = distS[n];
    if (D >= INF / 2) { printf("-1\n0\n"); return 0; }
    vector<char> active(n + 1, 0);
    vector<ll> hs;
    hs.reserve(n);
    for (int v = 1; v <= n; v++) {
        if (distS[v] < INF / 2 && distT[v] < INF / 2 && distS[v] + distT[v] == D) {
            active[v] = 1;
            hs.push_back(h[v]);
        }
    }
    sort(hs.begin(), hs.end());
    hs.erase(unique(hs.begin(), hs.end()), hs.end());
    int K = (int)hs.size();
    int W = (K + 63) >> 6;
    vector<int> hIdx(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (active[v]) hIdx[v] = (int)(lower_bound(hs.begin(), hs.end(), h[v]) - hs.begin());
    }
    vector<vector<int> > pred(n + 1);
    for (int i = 0; i < m; i++) {
        int u = eu[i], v = ev[i];
        if (!active[u] || !active[v]) continue;
        ll w = ew[i];
        if (distS[u] + w + distT[v] == D) pred[v].push_back(u);
        if (distS[v] + w + distT[u] == D) pred[u].push_back(v);
    }
    vector<int> order;
    order.reserve(n);
    for (int v = 1; v <= n; v++) if (active[v]) order.push_back(v);
    sort(order.begin(), order.end(), [&](int a, int b) {
        if (distS[a] != distS[b]) return distS[a] < distS[b];
        return a < b;
    });
    vector<uint64_t> S((size_t)(n + 1) * W);
    ll minH = hs.front(), maxH = hs.back();
    auto check = [&](ll delta) -> bool {
        for (size_t oi = 0; oi < order.size(); oi++) {
            int v = order[oi];
            uint64_t* row = &S[(size_t)v * W];
            memset(row, 0, sizeof(uint64_t) * W);
            if (v == 1) {
                int L = (int)(lower_bound(hs.begin(), hs.end(), h[v] - delta) - hs.begin());
                int R = hIdx[v];
                int wl = L >> 6, wr = R >> 6;
                uint64_t ml = (~0ULL) << (L & 63);
                uint64_t mr = ((R & 63) == 63) ? ~0ULL : ((1ULL << ((R & 63) + 1)) - 1);
                if (wl == wr) row[wl] = ml & mr;
                else {
                    row[wl] = ml;
                    for (int w = wl + 1; w < wr; w++) row[w] = ~0ULL;
                    row[wr] = mr;
                }
            } else {
                for (size_t pi = 0; pi < pred[v].size(); pi++) {
                    int u = pred[v][pi];
                    const uint64_t* src = &S[(size_t)u * W];
                    for (int w = 0; w < W; w++) row[w] |= src[w];
                }
                int L = (int)(lower_bound(hs.begin(), hs.end(), h[v] - delta) - hs.begin());
                int R = hIdx[v];
                int wl = L >> 6, wr = R >> 6;
                uint64_t ml = (~0ULL) << (L & 63);
                uint64_t mr = ((R & 63) == 63) ? ~0ULL : ((1ULL << ((R & 63) + 1)) - 1);
                for (int w = 0; w < wl; w++) row[w] = 0;
                for (int w = wr + 1; w < W; w++) row[w] = 0;
                if (wl == wr) row[wl] &= (ml & mr);
                else { row[wl] &= ml; row[wr] &= mr; }
            }
        }
        const uint64_t* nr = &S[(size_t)n * W];
        for (int w = 0; w < W; w++) if (nr[w]) return true;
        return false;
    };
    ll lo = -1, hi = maxH - minH;
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid;
        else lo = mid;
    }
    printf("%lld\n%lld\n", D, hi);
    return 0;
}
