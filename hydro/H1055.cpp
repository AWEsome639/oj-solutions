#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 62);

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    vector<int> offset(n + 2, 0), layerSize(n + 1, 0);
    int total = 0;
    for (int k = 1; k <= n; k++) {
        offset[k] = total;
        int s = n + 1 - k;
        layerSize[k] = s;
        total += s * s;
    }
    offset[n + 1] = total;
    vector<ll> w(total);
    vector<unsigned char> layerOf(total);
    for (int k = 1; k <= n; k++) {
        int s = layerSize[k];
        int base = offset[k];
        for (int i = 0; i < s; i++) {
            for (int j = 0; j < s; j++) {
                w[base + i * s + j] = (ll)readInt();
                layerOf[base + i * s + j] = (unsigned char)k;
            }
        }
    }
    vector<vector<pair<int, int> > > portals(total);
    for (int z = 0; z < m; z++) {
        int a = readInt(), b = readInt(), c = readInt();
        int x = readInt(), y = readInt(), zz = readInt();
        int t = readInt();
        int sa = layerSize[a];
        int src = offset[a] + (b - 1) * sa + (c - 1);
        int sx = layerSize[x];
        int dst = offset[x] + (y - 1) * sx + (zz - 1);
        portals[src].push_back(make_pair(dst, t));
    }
    vector<ll> dist(total, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    int start = offset[1];
    dist[start] = w[start];
    pq.push(make_pair(dist[start], start));
    int target = offset[n];
    while (!pq.empty()) {
        pair<ll, int> cur = pq.top(); pq.pop();
        ll d = cur.first; int u = cur.second;
        if (d != dist[u]) continue;
        if (u == target) break;
        int k = layerOf[u];
        int s = layerSize[k];
        int base = offset[k];
        int cell = u - base;
        int r = cell / s, c = cell % s;
        // same-layer neighbors (4 directions)
        if (r > 0) { int v = u - s; ll nd = d + w[v]; if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); } }
        if (r + 1 < s) { int v = u + s; ll nd = d + w[v]; if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); } }
        if (c > 0) { int v = u - 1; ll nd = d + w[v]; if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); } }
        if (c + 1 < s) { int v = u + 1; ll nd = d + w[v]; if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); } }
        // upper-layer neighbors
        if (k < n) {
            int su = s - 1;
            int b2 = offset[k + 1];
            int r0 = r > 0 ? r - 1 : 0;
            int r1 = r < su - 1 ? r : su - 1;
            // valid upper rows y in {r-1, r} intersect [0, su-1]
            int ylo = (r > 0) ? r - 1 : 0;
            int yhi = (r < su) ? r : su - 1;
            if (r == su) yhi = su - 1;
            int zlo = (c > 0) ? c - 1 : 0;
            int zhi = (c < su) ? c : su - 1;
            for (int y = ylo; y <= yhi; y++) {
                int rowBase = b2 + y * su;
                for (int z2 = zlo; z2 <= zhi; z2++) {
                    int v = rowBase + z2;
                    ll nd = d + w[v];
                    if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); }
                }
            }
            (void)r0; (void)r1;
        }
        // portals
        const vector<pair<int, int> >& pv = portals[u];
        for (size_t z = 0; z < pv.size(); z++) {
            int v = pv[z].first;
            ll nd = d + pv[z].second + w[v];
            if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); }
        }
    }
    printf("%lld\n", dist[target]);
    return 0;
}
