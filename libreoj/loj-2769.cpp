#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 25];
static size_t blen = 0, bpos = 0;
static inline int readInt() {
    int c;
    do {
        if (bpos == blen) { blen = fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (!blen) return 0; }
        c = (unsigned char)buf[bpos++];
    } while (c <= ' ');
    int sign = 1;
    if (c == '-') { sign = -1; c = (unsigned char)buf[bpos++]; }
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        if (bpos == blen) { blen = fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (!blen) break; }
        c = (unsigned char)buf[bpos++];
    }
    return x * sign;
}

typedef long long ll;
typedef __int128 i128;

struct HullLine { ll m, b; };

struct Hull {
    ll *ms, *bs;
    int cap, sz;
    void init(ll *m, ll *b, int c) { ms = m; bs = b; cap = c; sz = 0; }
    static inline i128 val(ll m, ll b, ll x) { return (i128)m * x + b; }
    inline void add(ll m, ll b) {
        while (sz >= 2) {
            ll m1 = ms[sz-2], b1 = bs[sz-2];
            ll m2 = ms[sz-1], b2 = bs[sz-1];
            // slopes strictly decrease; remove middle if x12 <= x23
            if ((i128)(b2 - b1) * (m2 - m) <= (i128)(b - b2) * (m1 - m2)) sz--;
            else break;
        }
        ms[sz] = m; bs[sz] = b; sz++;
    }
    inline i128 query(ll x) const {
        int l = 0, r = sz - 1;
        while (l < r) {
            int mid = (l + r) >> 1;
            if (val(ms[mid], bs[mid], x) <= val(ms[mid+1], bs[mid+1], x)) l = mid + 1;
            else r = mid;
        }
        return val(ms[l], bs[l], x);
    }
};

int main() {
    int n = readInt();
    int m = readInt();
    if (n <= 0) return 0;
    vector<int> posStart(m + 1), posLen(m + 1);
    vector<int> lineV; lineV.reserve(2000005);
    vector<ll> lineT; lineT.reserve(2000005);
    vector<int> eu, ev, ew;
    eu.reserve(1000000); ev.reserve(1000000); ew.reserve(1000000);
    int P = 0;
    for (int i = 0; i < m; i++) {
        int s = readInt();
        posStart[i] = P;
        int len = s + 1;
        posLen[i] = len;
        int vprev = readInt();
        ll tpref = 0;
        lineV.push_back(vprev);
        lineT.push_back(0);
        P++;
        for (int j = 1; j <= s; j++) {
            int t = readInt();
            int vnext = readInt();
            eu.push_back(vprev); ev.push_back(vnext); ew.push_back(t);
            tpref += t;
            lineV.push_back(vnext);
            lineT.push_back(tpref);
            P++;
            vprev = vnext;
        }
    }
    // CSR
    vector<int> deg(n + 1, 0);
    int E = (int)eu.size();
    for (int i = 0; i < E; i++) deg[eu[i]]++;
    vector<int> off(n + 2, 0);
    for (int i = 1; i <= n; i++) off[i+1] = off[i] + deg[i];
    vector<int> to(E), wt(E), cur(n + 1);
    for (int i = 1; i <= n; i++) cur[i] = off[i];
    for (int i = 0; i < E; i++) { int p = cur[eu[i]]++; to[p] = ev[i]; wt[p] = ew[i]; }
    vector<int>().swap(eu); vector<int>().swap(ev); vector<int>().swap(ew);

    const ll INF = (ll)4e18;
    vector<ll> dist(n + 1, INF);
    {
        priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
        dist[1] = 0;
        pq.push(make_pair(0LL, 1));
        while (!pq.empty()) {
            pair<ll,int> top = pq.top(); pq.pop();
            ll d = top.first; int u = top.second;
            if (d != dist[u]) continue;
            for (int i = off[u]; i < off[u+1]; i++) {
                int v = to[i];
                ll nd = d + wt[i];
                if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); }
            }
        }
    }
    if (dist[n] == INF) { printf("-1\n"); return 0; }

    // group positions on each line by key = dist[v] - T
    vector<ll> key(P, 0);
    for (int p = 0; p < P; p++) {
        if (dist[lineV[p]] != INF) key[p] = dist[lineV[p]] - lineT[p];
        else key[p] = (ll)4e18;
    }
    vector<int> groupOf(P, -1);
    vector<int> groupOffset, groupSize;
    groupOffset.reserve(P + 1); groupSize.reserve(P + 1);
    vector<int> idx;
    int cumCap = 0;
    for (int i = 0; i < m; i++) {
        int start = posStart[i], len = posLen[i];
        idx.clear();
        for (int p = start; p < start + len; p++) if (dist[lineV[p]] != INF) idx.push_back(p);
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            if (key[a] != key[b]) return key[a] < key[b];
            return lineT[a] < lineT[b];
        });
        int sz = (int)idx.size();
        for (int l = 0; l < sz; ) {
            int r = l + 1;
            while (r < sz && key[idx[r]] == key[idx[l]]) r++;
            int g = (int)groupSize.size();
            groupOffset.push_back(cumCap);
            groupSize.push_back(0);
            cumCap += (r - l);
            for (int k = l; k < r; k++) groupOf[idx[k]] = g;
            l = r;
        }
    }
    vector<ll>().swap(key);

    int G = (int)groupSize.size();
    vector<ll> mArr(cumCap), bArr(cumCap);
    vector<int> hsz(G, 0); // current size; use offsets
    // helper lambdas operating on group g
    auto addLine = [&](int g, ll mnew, ll bnew) {
        int base = groupOffset[g];
        int &sz = hsz[g];
        while (sz >= 2) {
            ll m1 = mArr[base+sz-2], b1 = bArr[base+sz-2];
            ll m2 = mArr[base+sz-1], b2 = bArr[base+sz-1];
            if ((i128)(b2 - b1) * (m2 - mnew) <= (i128)(bnew - b2) * (m1 - m2)) sz--;
            else break;
        }
        mArr[base+sz] = mnew; bArr[base+sz] = bnew; sz++;
    };
    auto queryHull = [&](int g, ll x) -> i128 {
        int base = groupOffset[g];
        int l = 0, r = hsz[g] - 1;
        while (l < r) {
            int mid = (l + r) >> 1;
            i128 v1 = (i128)mArr[base+mid] * x + bArr[base+mid];
            i128 v2 = (i128)mArr[base+mid+1] * x + bArr[base+mid+1];
            if (v1 <= v2) l = mid + 1; else r = mid;
        }
        return (i128)mArr[base+l] * x + bArr[base+l];
    };

    // occurrences per city
    vector<int> head(n + 1, -1), nxt(P, -1);
    for (int p = 0; p < P; p++) {
        if (dist[lineV[p]] == INF) continue;
        int v = lineV[p];
        nxt[p] = head[v]; head[v] = p;
    }
    vector<int> cities;
    cities.reserve(n);
    for (int v = 1; v <= n; v++) if (dist[v] != INF) cities.push_back(v);
    sort(cities.begin(), cities.end(), [&](int a, int b) { return dist[a] < dist[b]; });

    vector<ll> dp(n + 1, -1);
    for (int ci = 0; ci < (int)cities.size(); ci++) {
        int u = cities[ci];
        if (u == 1) {
            dp[u] = 0;
        } else {
            ll best = -1;
            for (int p = head[u]; p != -1; p = nxt[p]) {
                int g = groupOf[p];
                if (hsz[g] == 0) continue;
                ll T = lineT[p];
                i128 cand = queryHull(g, T) + (i128)T * T;
                if (cand > best) best = (ll)cand;
            }
            dp[u] = best < 0 ? 0 : best;
        }
        for (int p = head[u]; p != -1; p = nxt[p]) {
            int g = groupOf[p];
            ll T = lineT[p];
            ll b = dp[u] + T * T;
            addLine(g, -2 * T, b);
        }
    }
    printf("%lld %lld\n", dist[n], dp[n]);
    return 0;
}
