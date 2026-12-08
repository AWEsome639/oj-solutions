/*
 * Luogu P2620 - Wormholes (wormholes: land on B -> instant teleport to E)
 *
 * Model: a position that is some wormhole entrance B can never be *stood on*,
 * because arriving there teleports you at once.  Therefore the journey is a
 * sequence of
 *    (1) walking forward  u -> v   with steps in [1..S], never landing on a B
 *        strictly between u and v (the final landing v may be a B: that is how
 *        a wormhole is entered), and
 *    (2) zero-cost teleports  B -> E  (E itself is followed through the chain
 *        of entrances until a non-entrance position is reached).
 *
 * Only the positions {0, W} U {B} U {resolved E} can ever matter: a walk
 * segment always ends either on an entrance (to teleport) or on W.
 * Edges get weight = minimum number of unit moves, then shortest path.
 *
 * Minimum moves of one walk segment.  Let x be the current position.  With no
 * forbidden landing place the greedy "move S" is optimal; when x+S is an
 * entrance we must land lower.  Greedy is optimal: if y_j is the greedy
 * position after j steps and x_j any other feasible position, then
 * y_j >= x_j by induction (a feasible x_{j+1} is a non-entrance inside
 * [x_j+1, x_j+S] which is also inside the greedy window unless it is behind,
 * in which case greedy is even further).  So the greedy path reaches ">= v"
 * in the minimum number of steps, and its last jump can always be shortened
 * to land exactly on v (v is never a forbidden place).
 *
 * The walk is accelerated: while x+S is not an entrance every step adds S, so
 * whole blocks are crossed in one jump.  Each entrance can block the greedy
 * path at most once (x only grows, so the blocker x+S only grows), hence one
 * walkDist does at most 2P+1 loop iterations and O(P^2) work.
 * Complexity per test case: O(P^2) nodes/edges, O(P^2) per edge, O(P^4) total
 * (<= 2.6e6 for P=40), memory O(P^2).  Nothing depends on W or on the answer,
 * so W = 1e9 is as cheap as W = 100 -- this is exactly what the old interval
 * simulation missed (it degraded to one step per iteration and TLEd).
 */
#include <cstdio>
#include <cstring>
#include <climits>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long ll;

static const ll INF = (ll)4000000000000000000LL;

static int S; /* step bound of the current test case */

/* p in Bs[lo..hi) ? */
static bool inRange(const vector<ll>& Bs, int lo, int hi, ll p) {
    int a = lo, b = hi;
    while (a < b) {
        int m = (a + b) >> 1;
        if (Bs[m] < p) a = m + 1; else b = m;
    }
    return a < hi && Bs[a] == p;
}

/* minimum number of moves from u to v (u < v) when the only places that may
 * not be landed on are Bs[lo..hi) (all of them strictly inside (u,v)). */
static ll walkDist(ll u, ll v, const vector<ll>& Bs, int lo, int hi) {
    if (u == v) return 0;
    ll steps = 0, x = u;
    for (;;) {
        if (x + S >= v) return steps + 1;        /* last move: land on v */
        ll need = (v - x + S - 1) / S;           /* moves left without trouble */
        ll safe = INF;                           /* first i with x+i*S forbidden */
        for (int k = lo; k < hi; k++) {
            ll p = Bs[k];
            if (p > x && (p - x) % S == 0) {
                ll i = (p - x) / S;
                if (i < safe) safe = i;
            }
        }
        ll take = need - 1;                      /* keep one move to finish */
        if (safe - 1 < take) take = safe - 1;    /* never jump onto an entrance */
        if (take > 0) { x += take * (ll)S; steps += take; continue; }
        ll g = x + S;                            /* greedy: largest legal place */
        while (g > x && inRange(Bs, lo, hi, g)) g--;
        if (g <= x) return INF;                  /* S consecutive entrances: stuck */
        x = g;
        steps++;
    }
}

int main() {
    int W;
    while (scanf("%d", &W) == 1 && W != 0) {
        int P;
        if (scanf("%d %d", &S, &P) != 2) break;
        vector<ll> B(P), E(P);
        for (int i = 0; i < P; i++) {
            long long b, e;
            if (scanf("%lld %lld", &b, &e) != 2) return 0;
            B[i] = b; E[i] = e;
        }
        /* enter B, teleport to E; if E is again an entrance keep teleporting */
        vector<ll> outv(P, 0);
        vector<char> good(P, 1);
        for (int i = 0; i < P; i++) {
            ll cur = E[i];
            int guard = 0;
            bool cyc = false;
            for (;;) {
                int j = -1;
                for (int k = 0; k < P; k++) if (B[k] == cur) { j = k; break; }
                if (j < 0) break;
                cur = E[j];
                if (++guard > P) { cyc = true; break; }
            }
            if (cyc) good[i] = 0; else outv[i] = cur;
        }
        /* nodes */
        vector<ll> xs;
        xs.push_back(0);
        xs.push_back((ll)W);
        for (int i = 0; i < P; i++) {
            xs.push_back(B[i]);
            if (good[i]) xs.push_back(outv[i]);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int n = (int)xs.size();
        vector<ll> Bs = B;
        sort(Bs.begin(), Bs.end());
        Bs.erase(unique(Bs.begin(), Bs.end()), Bs.end());
        vector<char> isB(n, 0);
        for (int i = 0; i < n; i++) isB[i] = (char)binary_search(Bs.begin(), Bs.end(), xs[i]);
        int src = (int)(lower_bound(xs.begin(), xs.end(), (ll)0) - xs.begin());
        int dst = (int)(lower_bound(xs.begin(), xs.end(), (ll)W) - xs.begin());
        /* walking edges */
        vector<vector<ll> > w(n, vector<ll>(n, INF));
        vector<char> target(n, 0);
        for (int i = 0; i < n; i++) target[i] = (char)(isB[i] || xs[i] == (ll)W);
        for (int i = 0; i < n; i++) {
            if (isB[i]) continue;                /* an entrance is never stood on */
            int lo = (int)(upper_bound(Bs.begin(), Bs.end(), xs[i]) - Bs.begin());
            for (int j = i + 1; j < n; j++) {
                if (!target[j]) continue;        /* walking through a plain point is never better */
                int hi = (int)(lower_bound(Bs.begin(), Bs.end(), xs[j]) - Bs.begin());
                w[i][j] = walkDist(xs[i], xs[j], Bs, lo, hi);
            }
        }
        /* Dijkstra, n <= 2 + 2P <= 82 */
        vector<ll> dist(n, INF);
        vector<char> used(n, 0);
        dist[src] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            ll best = INF;
            for (int i = 0; i < n; i++) if (!used[i] && dist[i] < best) { best = dist[i]; u = i; }
            if (u < 0) break;
            used[u] = 1;
            if (u == dst) break;
            for (int i = 0; i < P; i++) {        /* zero-cost teleports */
                if (good[i] && B[i] == xs[u]) {
                    int v = (int)(lower_bound(xs.begin(), xs.end(), outv[i]) - xs.begin());
                    if (dist[v] > dist[u]) dist[v] = dist[u];
                }
            }
            for (int v = 0; v < n; v++) {
                if (v == u || w[u][v] >= INF) continue;
                if (dist[v] > dist[u] + w[u][v]) dist[v] = dist[u] + w[u][v];
            }
        }
        if (dist[dst] >= INF / 2) printf("-1\n"); else printf("%lld\n", dist[dst]);
    }
    return 0;
}
