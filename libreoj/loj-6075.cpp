#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static const ll INF = (ll)4e18;
static const ll CAP = (ll)3e12;

struct Edge { int u, v; ll w; };
struct Line { ll k, w; };
struct Frac { ll num, den; }; // den > 0
struct Seg { ll l, r, k, w; };

static ll floordiv(ll a, ll b) { // b > 0
    if (a >= 0) return a / b;
    return -((-a + b - 1) / b);
}
static ll ceildiv(ll a, ll b) { // b > 0
    return -floordiv(-a, b);
}

// lines sorted by slope descending (k large -> small); return integer segments on [0, CAP]
static vector<Seg> buildSegs(const vector<ll>& best) {
    vector<Seg> res;
    // collect finite lines with slope k descending
    vector<Line> lines;
    for (int k = (int)best.size() - 1; k >= 1; --k)
        if (best[k] < INF / 2) lines.push_back({k, best[k]});
    if (lines.empty()) return res;
    vector<Line> h;
    vector<Frac> st; // start of each hull line; st[0] unused (-inf)
    for (size_t idx = 0; idx < lines.size(); ++idx) {
        Line ln = lines[idx];
        while (!h.empty()) {
            // intersection of ln (later, smaller slope) and h.back()
            // ln.k * x + ln.w <= h.k * x + h.w  => x >= (ln.w - h.w)/(h.k - ln.k)
            Frac x{ln.w - h.back().w, h.back().k - ln.k};
            if (h.size() == 1) {
                // compare with -inf: never pops first line (it is optimal for very negative x)
                h.push_back(ln);
                st.push_back(x);
                goto inserted;
            }
            // if x <= start of h.back(), pop h.back()
            Frac sback = st.back();
            if ((i128)x.num * sback.den <= (i128)sback.num * x.den) {
                h.pop_back();
                st.pop_back();
            } else {
                h.push_back(ln);
                st.push_back(x);
                goto inserted;
            }
        }
        // h empty
        h.push_back(ln);
        st.push_back({0, 1}); // placeholder, ignored for i==0
    inserted:;
    }
    int hs = (int)h.size();
    for (int i = 0; i < hs; ++i) {
        ll L;
        if (i == 0) L = 0;
        else {
            L = ceildiv(st[i].num, st[i].den);
            if (L < 0) L = 0;
        }
        ll R;
        if (i + 1 < hs) {
            R = ceildiv(st[i + 1].num, st[i + 1].den) - 1;
            if (R > CAP) R = CAP;
        } else R = CAP;
        if (L < 0) L = 0;
        if (L <= R && R >= 0) res.push_back({L, R, h[i].k, h[i].w});
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m, s, t;
        cin >> n >> m >> s >> t;
        vector<Edge> edges;
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v; ll w;
            cin >> u >> v >> w;
            edges.push_back({u, v, w});
        }
        int kk;
        cin >> kk;
        vector<char> inA(n + 1, 0);
        for (int i = 0; i < kk; ++i) { int x; cin >> x; inA[x] = 1; }

        // exact-hop DP:
        // f[v] = min weight walk s->v with k edges, all vertices in A (restricted)
        // g[v] = min weight walk s->v with k edges, visited at least one vertex outside A
        vector<ll> bestR(n, INF), bestNR(n, INF);
        vector<ll> f(n + 1, INF), g(n + 1, INF), nf(n + 1), ng(n + 1);
        f[s] = 0;
        for (int step = 1; step <= n - 1; ++step) {
            fill(nf.begin(), nf.end(), INF);
            fill(ng.begin(), ng.end(), INF);
            for (size_t ei = 0; ei < edges.size(); ++ei) {
                int u = edges[ei].u, v = edges[ei].v;
                ll w = edges[ei].w;
                // u -> v
                if (f[u] < INF / 2) {
                    ll nw = f[u] + w;
                    if (inA[v]) { if (nw < nf[v]) nf[v] = nw; }
                    else { if (nw < ng[v]) ng[v] = nw; }
                }
                if (g[u] < INF / 2) {
                    ll nw = g[u] + w;
                    if (nw < ng[v]) ng[v] = nw;
                }
                // v -> u
                if (f[v] < INF / 2) {
                    ll nw = f[v] + w;
                    if (inA[u]) { if (nw < nf[u]) nf[u] = nw; }
                    else { if (nw < ng[u]) ng[u] = nw; }
                }
                if (g[v] < INF / 2) {
                    ll nw = g[v] + w;
                    if (nw < ng[u]) ng[u] = nw;
                }
            }
            f.swap(nf);
            g.swap(ng);
            bestR[step] = f[t];
            bestNR[step] = g[t];
        }

        // restricted unreachable -> impossible for every c
        bool anyR = false, anyNR = false;
        for (int step = 1; step <= n - 1; ++step) {
            if (bestR[step] < INF / 2) anyR = true;
            if (bestNR[step] < INF / 2) anyNR = true;
        }
        if (!anyR) { cout << "Impossible\n"; continue; }
        if (!anyNR) { cout << "Infinity\n"; continue; }

        vector<Seg> sr = buildSegs(bestR);
        vector<Seg> sn = buildSegs(bestNR);

        // R(c) <= NR(c) means full shortest distance equals restricted one.
        ll ans = -1;
        size_t i = 0, j = 0;
        while (i < sr.size() && j < sn.size()) {
            ll l = max(sr[i].l, sn[j].l);
            ll r = min(sr[i].r, sn[j].r);
            if (l <= r) {
                // (kR - kNR) * c <= wNR - wR
                ll d = sr[i].k - sn[j].k;
                ll rhs = sn[j].w - sr[i].w;
                ll best = -1;
                if (d == 0) {
                    if (rhs >= 0) best = r;
                } else if (d > 0) {
                    ll lim = floordiv(rhs, d);
                    ll v = min(r, lim);
                    if (v >= l) best = v;
                } else {
                    // d < 0: c >= ceil((-rhs)/(-d))
                    ll thr = ceildiv(-rhs, -d);
                    ll v = max(l, thr);
                    if (v <= r) best = r;
                }
                if (best > ans) ans = best;
            }
            if (sr[i].r < sn[j].r) ++i;
            else if (sn[j].r < sr[i].r) ++j;
            else { ++i; ++j; }
        }
        if (ans < 0) cout << "Impossible\n";
        else if (ans >= CAP) cout << "Infinity\n";
        else cout << ans << '\n';
    }
    return 0;
}
