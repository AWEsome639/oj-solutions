#include <bits/stdc++.h>
using namespace std;

/*
 * SPOJ MTRAIN - Locomotive
 *
 * Model
 * -----
 * Both locomotives move continuously along the railroad network (arbitrary
 * speed, may stop anywhere, may move simultaneously).  The radio constraint
 * is  |mirko(t) - slavko(t)| <= D  at every instant.
 *
 * Therefore a feasible tour is exactly a continuous path inside
 *        C = { (m,s) in |G| x |G| : |m - s| <= D }
 * (|G| = geometric realisation of the network, edges are straight segments).
 * Since any path in C can be driven (speeds are unbounded) and any feasible
 * tour is a path in C, the set of configurations Slavko can ever be in is the
 * path-component of C that contains (U,V).  C is a compact finite cell complex,
 * hence path components == connected components.
 *
 * Cell decomposition of C  (a point of |G| is either a town or lies in the
 * interior of exactly one track -- "tracks may be switched in towns only"):
 *   VV(u,v) : Mirko at town u, Slavko at town v            (a point)
 *   VE(u,f) : Mirko at town u, Slavko on track f            {u} x I(u,f)
 *   EV(e,v) : Mirko on track e, Slavko at town v            I(v,e) x {v}
 *   EE(e,f) : Mirko on track e, Slavko on track f           subset of [0,1]^2
 * I(.,.) = { t : distance <= D } is an interval (distance along a segment is
 * convex), and EE(e,f) = {(t,s) : |p_e(t)-q_f(s)| <= D} is the inverse image
 * of a disc under an affine map intersected with the unit square, hence CONVEX.
 * So every cell is connected.
 *
 * Two cells intersect only as follows (all intersections are connected):
 *   EE(e,f) ~ VE(u,f) for u an endpoint of e,   nonempty  <=>  VE(u,f) exists
 *   EE(e,f) ~ EV(e,v) for v an endpoint of f,   nonempty  <=>  EV(e,v) exists
 *   EE(e,f) ~ EE(e',f')  only through a shared VE / EV / VV cell
 *   VV(u,v) ~ VE(u,f) for every track f incident to v
 *   VV(u,v) ~ EV(g,v) for every track g incident to u
 * (VE(u,f) and EV(f,u) both exist exactly when dist(town u, segment f) <= D.)
 *
 * Existence tests:
 *   VV(u,v) exists  <=>  |u-v| <= D
 *   VE(u,f) exists  <=>  dist(point u, segment f) <= D      (= EV(f,u) exists)
 *   EE(e,f) exists  <=>  dist(segment e, segment f) <= D
 *
 * Crucial simplification: dist(seg e, seg f) <= dist(endpoint of e, seg f),
 * so if any of the four face cells VE(ea,f), VE(eb,f), EV(e,fa), EV(e,fb)
 * exists then EE(e,f) exists as well and glues those faces together.
 * If none of the four exists, EE(e,f) does not touch the boundary of the
 * square, i.e. it is an isolated connected component of C (its closure meets
 * no other cell), and it can never contain the start configuration (U,V)
 * (both locomotives start in towns).  Such pairs can be ignored.
 * => the segment/segment distance is never needed; only point/segment tests.
 *
 * Answer: town w is visitable iff some reachable cell contains a configuration
 * with Slavko at w, i.e. iff VV(u,w) (some u) or EV(e,w) (some e) is in the
 * component of (U,V).  (A VE / EE cell puts Slavko at a town only through its
 * end points, which are exactly the VV / EV cells it is glued to.)
 *
 * All comparisons are exact: D has two decimals, so D = K/100 with integer K
 * and  dist^2 <= D^2  <=>  10000 * dist^2 <= K^2.  Point/segment distance uses
 * the rational form  dist^2 = L - n^2/m  (L,n,m integers) so no floating point
 * error can flip a boundary case (the second sample contains exact ties).
 *
 * Complexity: O(N*P) point/segment tests + O(P^2) union-find work
 *             (N <= 100, P <= 3000  ->  9*10^6 pairs), memory O(N*P).
 */

typedef long long ll;
typedef __int128 i128;

static ll gK;                      /* D*100 */
static i128 gK2;                   /* (D*100)^2, kept wide so no input can overflow */

static inline bool pp_le(ll ax, ll ay, ll bx, ll by) {   /* |ab| <= D ? */
    i128 dx = (i128)ax - bx, dy = (i128)ay - by;
    return (i128)10000 * (dx * dx + dy * dy) <= gK2;
}

/* squared distance from point p to segment ab, compared with D^2, exactly */
static inline bool ps_le(ll px, ll py, ll ax, ll ay, ll bx, ll by) {
    i128 ux = (i128)bx - ax, uy = (i128)by - ay;
    i128 m = ux * ux + uy * uy;
    if (m == 0) return pp_le(px, py, ax, ay);            /* degenerate segment */
    i128 wx = (i128)px - ax, wy = (i128)py - ay;
    i128 n = wx * ux + wy * uy;
    if (n <= 0) return pp_le(px, py, ax, ay);            /* closest = a */
    if (n >= m) return pp_le(px, py, bx, by);            /* closest = b */
    i128 L = wx * wx + wy * wy;
    /* dist^2 = L - n^2/m ;  want 10000*(L*m - n^2) <= K^2 * m   (m > 0) */
    i128 lhs = (i128)10000 * (L * m - n * n);
    i128 rhs = gK2 * m;
    return lhs <= rhs;
}

/* parse a decimal literal exactly into round(value*100) */
static ll parseHundredths(const string &s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == 'e' || s[i] == 'E')
            return (ll)llroundl(strtold(s.c_str(), 0) * 100.0L);
    size_t i = 0;
    int sign = 1;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) { if (s[i] == '-') sign = -1; i++; }
    ll ip = 0;
    while (i < s.size() && isdigit((unsigned char)s[i])) { ip = ip * 10 + (s[i] - '0'); i++; }
    ll frac = 0; int cnt = 0; int extra = -1;
    if (i < s.size() && s[i] == '.') {
        i++;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            if (cnt < 2) { frac = frac * 10 + (s[i] - '0'); cnt++; }
            else if (cnt == 2) { extra = s[i] - '0'; }
            i++;
        }
    }
    while (cnt < 2) { frac *= 10; cnt++; }
    ll K = (ip * 100 + frac) * sign;
    if (extra >= 5) K += sign;
    return K;
}

static bool gBad = false;          /* set when the input is truncated / unreadable */

static ll readIntToken() {
    string s;
    if (!(cin >> s)) { gBad = true; return 0; }
    return (ll)llroundl(strtold(s.c_str(), 0));
}

struct DSU {
    vector<int> p, rk;
    void init(int n) { p.resize(n); rk.assign(n, 0); for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void uni(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (rk[a] < rk[b]) swap(a, b);
        p[b] = a;
        if (rk[a] == rk[b]) rk[a]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string tok;
    while (!gBad && (cin >> tok)) {
        ll Nll = (ll)llroundl(strtold(tok.c_str(), 0));
        ll Pll = readIntToken();
        string Ds;
        if (gBad || !(cin >> Ds)) break;
        /* sanity bounds: the statement guarantees 2<=N<=100, 1<=P<=3000; the caps
           below only stop a corrupt stream from blowing up memory */
        if (Nll < 1 || Nll > 100000 || Pll < 0 || Pll > 1000000) break;
        if (Nll * Pll > 5000000LL) break;
        int N = (int)Nll, P = (int)Pll;

        gK = parseHundredths(Ds);
        gK2 = (i128)gK * (i128)gK;

        vector<ll> X(N), Y(N);
        for (int i = 0; i < N; i++) { X[i] = readIntToken(); Y[i] = readIntToken(); }
        if (gBad) break;
        vector<int> ea(P), eb(P);
        for (int i = 0; i < P; i++) {
            ll a = readIntToken(), b = readIntToken();
            ea[i] = (int)(a - 1); eb[i] = (int)(b - 1);
            if (ea[i] < 0 || ea[i] >= N) ea[i] = 0;
            if (eb[i] < 0 || eb[i] >= N) eb[i] = 0;
        }
        if (gBad) break;
        ll Ull = readIntToken(), Vll = readIntToken();
        if (gBad) break;
        int U = (int)(Ull - 1), V = (int)(Vll - 1);
        if (U < 0 || U >= N) U = 0;
        if (V < 0 || V >= N) V = 0;

        const int NN = N * N, NP = N * P;
        const int BASE_VE = NN, BASE_EV = NN + NP;
        const int TOT = NN + 2 * NP;

        DSU dsu;
        dsu.init(TOT);

        /* ok[v*P+e] : dist(town v, segment e) <= D   (== VE(v,e) exists == EV(e,v) exists) */
        vector<char> ok((size_t)max(NP, 1), 0);
        for (int v = 0; v < N; v++)
            for (int e = 0; e < P; e++)
                ok[(size_t)v * P + e] = ps_le(X[v], Y[v], X[ea[e]], Y[ea[e]], X[eb[e]], Y[eb[e]]);

        /* vv[u*N+v] : |u-v| <= D */
        vector<char> vv((size_t)NN, 0);
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++)
                vv[(size_t)u * N + v] = pp_le(X[u], Y[u], X[v], Y[v]);

        vector<vector<int> > inc(N);
        for (int e = 0; e < P; e++) {
            inc[ea[e]].push_back(e);
            if (eb[e] != ea[e]) inc[eb[e]].push_back(e);
        }

        /* rule 2 : a configuration "Mirko in u, Slavko in v" belongs to every
           VE(u,f) with f incident to v and to every EV(g,v) with g incident to u */
        for (int u = 0; u < N; u++) {
            for (int v = 0; v < N; v++) {
                if (!vv[(size_t)u * N + v]) continue;
                int a = u * N + v;
                for (size_t i = 0; i < inc[v].size(); i++) {
                    int f = inc[v][i];
                    dsu.uni(a, BASE_VE + u * P + f);
                }
                for (size_t i = 0; i < inc[u].size(); i++) {
                    int g = inc[u][i];
                    dsu.uni(a, BASE_EV + (size_t)g * N + v);
                }
            }
        }

        /* rule 1 : EE(e,f) glues its four (existing) face cells together */
        for (int e = 0; e < P; e++) {
            int ae = ea[e], be = eb[e];
            const char *okA = &ok[(size_t)ae * P];
            const char *okB = &ok[(size_t)be * P];
            for (int f = 0; f < P; f++) {
                int A = okA[f];
                int B = okB[f];
                int C = ok[(size_t)ea[f] * P + e];
                int Dd = ok[(size_t)eb[f] * P + e];
                if (A + B + C + Dd < 2) continue;
                int ids[4], c = 0;
                if (A) ids[c++] = BASE_VE + ae * P + f;
                if (B) ids[c++] = BASE_VE + be * P + f;
                if (C) ids[c++] = BASE_EV + (size_t)e * N + ea[f];
                if (Dd) ids[c++] = BASE_EV + (size_t)e * N + eb[f];
                for (int i = 1; i < c; i++) dsu.uni(ids[0], ids[i]);
            }
        }

        vector<char> reach(N, 0);
        reach[V] = 1;                       /* Slavko starts in V */
        if (vv[(size_t)U * N + V]) {
            int r = dsu.find(U * N + V);
            for (int u = 0; u < N; u++)
                for (int v = 0; v < N; v++)
                    if (vv[(size_t)u * N + v] && dsu.find(u * N + v) == r) reach[v] = 1;
            for (int e = 0; e < P; e++)
                for (int v = 0; v < N; v++)
                    if (ok[(size_t)v * P + e] && dsu.find(BASE_EV + (size_t)e * N + v) == r) reach[v] = 1;
        }

        for (int v = 0; v < N; v++)
            if (reach[v]) cout << (v + 1) << "\n";
    }
    return 0;
}
