#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;
typedef long long ll;

static const ll INF = (ll)4e18;

static char* inPtr = 0;
static vector<char> inBuf;
static void initInput() {
    size_t cap = 1 << 20, len = 0;
    inBuf.resize(cap + 1);
    while (true) {
        if (len == cap) { cap *= 2; inBuf.resize(cap + 1); }
        size_t r = fread(&inBuf[len], 1, cap - len, stdin);
        len += r;
        if (r == 0) break;
    }
    inBuf[len] = 0;
    inPtr = &inBuf[0];
}
static inline ll readLL() {
    char* p = inPtr;
    while (*p && (*p < '0' || *p > '9') && *p != '-') ++p;
    bool neg = false;
    if (*p == '-') { neg = true; ++p; }
    ll v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
    inPtr = p;
    return neg ? -v : v;
}

struct Edge { int to, next; ll w; };

// monotone radix heap for unsigned long long keys
struct RadixHeap {
    unsigned long long last;
    vector<pair<unsigned long long, int> > b[65];
    size_t sz;
    RadixHeap() : last(0), sz(0) {}
    static inline int idx(unsigned long long x, unsigned long long last) {
        if (x == last) return 0;
        return 64 - __builtin_clzll(x ^ last);
    }
    inline bool empty() const { return sz == 0; }
    inline void push(unsigned long long key, int val) {
        b[idx(key, last)].push_back(make_pair(key, val));
        ++sz;
    }
    inline pair<unsigned long long, int> pop() {
        if (b[0].empty()) {
            int i = 1;
            while (b[i].empty()) ++i;
            unsigned long long mn = ~0ULL;
            for (size_t t = 0; t < b[i].size(); ++t) if (b[i][t].first < mn) mn = b[i][t].first;
            last = mn;
            for (size_t t = 0; t < b[i].size(); ++t) {
                pair<unsigned long long, int> p = b[i][t];
                b[idx(p.first, last)].push_back(p);
            }
            b[i].clear();
        }
        pair<unsigned long long, int> res = b[0].back();
        b[0].pop_back();
        --sz;
        return res;
    }
};

int main() {
    freopen("robot.in", "r", stdin);
    freopen("robot.out", "w", stdout);
    initInput();
    ll c = readLL(); (void)c;
    int n = (int)readLL(), m = (int)readLL(), k = (int)readLL();
    vector<ll> prefV(k + 2, 0), prefW(k + 2, 0);
    for (int i = 1; i < k; ++i) prefV[i] = prefV[i - 1] + readLL();
    if (k >= 1) prefV[k] = prefV[k - 1];
    prefW[1] = 0;
    for (int i = 2; i <= k; ++i) prefW[i] = prefW[i - 1] + readLL();

    vector<int> dx(n + 1, 0);
    vector<int> roadX, roadJ, roadY;
    vector<ll> roadZ;
    roadX.reserve(m); roadJ.reserve(m); roadY.reserve(m); roadZ.reserve(m);
    // incoming road indices per vertex (flat linked list)
    vector<int> headIn(n + 1, -1);
    vector<int> inNext(m, -1), inVal(m, 0);
    for (int x = 1; x <= n; ++x) {
        int d = (int)readLL();
        dx[x] = d;
        for (int j = 1; j <= d; ++j) {
            int y = (int)readLL();
            ll z = readLL();
            int r = (int)roadX.size();
            roadX.push_back(x); roadJ.push_back(j); roadY.push_back(y); roadZ.push_back(z);
            inVal[r] = j;
            inNext[r] = headIn[y];
            headIn[y] = r;
        }
    }

    // For each vertex x: state values = {1..dx[x]} + sorted unique incoming indices > dx[x]
    vector<int> off(n + 2, 0), szv(n + 1, 0);
    vector<int> flatVals;
    flatVals.reserve(2 * (size_t)m + 2);
    vector<int> extras;
    for (int x = 1; x <= n; ++x) {
        extras.clear();
        for (int e = headIn[x]; e != -1; e = inNext[e]) if (inVal[e] > dx[x]) extras.push_back(inVal[e]);
        if (x == 1 && dx[1] == 0) extras.push_back(1); // start state (1,1)
        if (!extras.empty()) {
            sort(extras.begin(), extras.end());
            extras.erase(unique(extras.begin(), extras.end()), extras.end());
        }
        off[x] = (int)flatVals.size();
        int base = off[x];
        int d = dx[x];
        for (int j = 1; j <= d; ++j) flatVals.push_back(j);
        for (size_t t = 0; t < extras.size(); ++t) flatVals.push_back(extras[t]);
        szv[x] = (int)flatVals.size() - base;
    }
    int S = (int)flatVals.size();
    (void)off; 

    vector<int> head(S, -1);
    vector<Edge> edges;
    edges.reserve(6 * (size_t)m + 16);
    auto addEdge = [&](int u, int v, ll w) {
        Edge e; e.to = v; e.next = head[u]; e.w = w;
        head[u] = (int)edges.size();
        edges.push_back(e);
    };
    for (int x = 1; x <= n; ++x) {
        int base = off[x], sz = szv[x];
        for (int t = 0; t + 1 < sz; ++t) {
            int a = flatVals[base + t], b = flatVals[base + t + 1];
            int idA = base + t, idB = base + t + 1;
            addEdge(idA, idB, prefV[b - 1] - prefV[a - 1]);
            addEdge(idB, idA, prefW[b] - prefW[a]);
        }
    }
    for (size_t r = 0; r < roadX.size(); ++r) {
        int x = roadX[r], j = roadJ[r], y = roadY[r];
        int u = off[x] + (j - 1);
        int idv;
        if (j <= dx[y]) idv = off[y] + (j - 1);
        else {
            int lo = off[y] + dx[y], hi = off[y] + szv[y];
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (flatVals[mid] < j) lo = mid + 1; else hi = mid;
            }
            idv = lo;
        }
        addEdge(u, idv, roadZ[r]);
    }

    vector<ll> dist(S, INF);
    int start = off[1]; // (1,1)
    dist[start] = 0;
    RadixHeap pq;
    pq.push(0, start);
    while (!pq.empty()) {
        pair<unsigned long long, int> top = pq.pop();
        unsigned long long d = top.first; int u = top.second;
        if (d != (unsigned long long)dist[u]) continue;
        for (int e = head[u]; e != -1; e = edges[e].next) {
            int v = edges[e].to;
            unsigned long long nd = d + (unsigned long long)edges[e].w;
            if (nd < (unsigned long long)dist[v]) { dist[v] = (ll)nd; pq.push(nd, v); }
        }
    }

    static char outbuf[1 << 20];
    int outlen = 0;
    auto emitNum = [&](ll val) {
        char tmp[24]; int tl = 0;
        if (val == 0) tmp[tl++] = '0';
        while (val > 0) { tmp[tl++] = (char)('0' + val % 10); val /= 10; }
        if (outlen + tl + 2 > (int)sizeof(outbuf)) { fwrite(outbuf, 1, outlen, stdout); outlen = 0; }
        for (int i = tl - 1; i >= 0; --i) outbuf[outlen++] = tmp[i];
    };
    for (int x = 1; x <= n; ++x) {
        ll ans = INF;
        int base = off[x], sz = szv[x];
        for (int t = 0; t < sz; ++t) {
            ll dd = dist[base + t];
            if (dd < ans) ans = dd;
        }
        if (ans >= INF) { outbuf[outlen++] = '-'; outbuf[outlen++] = '1'; }
        else emitNum(ans);
        outbuf[outlen++] = (x == n ? '\n' : ' ');
    }
    if (outlen) fwrite(outbuf, 1, outlen, stdout);
    return 0;
}
