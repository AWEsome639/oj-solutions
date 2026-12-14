// Hydro bzoj-P2152 / "Congcong and Keke" (China national training team)
//
// Problem: a tree on n vertices, every edge carries a positive integer
// weight.  Pick an ordered pair (u, v) uniformly among all n^2 ordered
// pairs (u = v allowed, distance 0).  Congcong wins iff dist(u, v) is a
// multiple of 3.  Print the winning probability as a reduced fraction a/b.
//
// Only distances modulo 3 matter, so every edge weight is reduced mod 3.
//
// O(n) tree DP (no point decomposition needed for this bound):
//
//   Root the tree at vertex 0.  For a vertex u let
//       cnt[u][r] = number of vertices x in the part of u's subtree merged
//                   so far with dist(u, x) === r (mod 3).
//   cnt[u][0] starts at 1: the vertex u itself.
//
//   Attach the children of u one at a time.  For a child v reached by an
//   edge of weight w (already mod 3), every path whose highest vertex (the
//   LCA of its endpoints) is u has one endpoint x in the already merged
//   part and the other endpoint y in v's subtree.  Then
//       dist(x, y) === dist(x, u) + w + dist(v, y)  (mod 3).
//   So for each residue r2 of y we need r1 = (3 - (w + r2) % 3) % 3 and
//   add cnt[u][r1] * cnt[v][r2] such unordered pairs.  After counting, v's
//   part is folded into u:
//       cnt[u][(r2 + w) % 3] += cnt[v][r2].
//
//   Counting before the merge is what makes every unordered pair be counted
//   exactly once, at its LCA (pairs inside one child subtree are handled
//   deeper).  The n pairs with u = v are added separately and every
//   unordered pair corresponds to two ordered pairs, hence
//       good ordered pairs = n + 2 * (unordered pairs counted above),
//       denominator        = n * n,
//   then both are divided by their gcd.
//
// The tree is processed with an explicit stack (BFS order + reversal), so
// there is no recursion and a path-shaped tree of 20000 vertices is safe.

#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

typedef long long ll;

static ll gcd_ll(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    vector<vector<pair<int, int> > > adj(n);
    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        ll w;
        if (scanf("%d %d %lld", &x, &y, &w) != 3) return 0;
        --x;
        --y;
        int r = (int)(((w % 3) + 3) % 3);
        adj[x].push_back(make_pair(y, r));
        adj[y].push_back(make_pair(x, r));
    }

    // Iterative BFS from the root, then process vertices in reverse order so
    // that every child is finished before its parent.
    vector<int> parent(n, -1), order;
    order.reserve(n);
    vector<int> stack_;
    stack_.reserve(n);
    parent[0] = -2;
    stack_.push_back(0);
    while (!stack_.empty()) {
        int u = stack_.back();
        stack_.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            if (v == parent[u]) continue;
            parent[v] = u;
            stack_.push_back(v);
        }
    }

    vector<ll> cnt(3 * (size_t)n, 0);
    ll pairs = 0;  // unordered pairs with distance divisible by 3

    for (int oi = n - 1; oi >= 0; --oi) {
        int u = order[oi];
        ll acc[3] = {1, 0, 0};  // cnt[u][.] while children are merged
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            if (parent[v] != u) continue;
            int w = adj[u][i].second;

            ll ch[3];
            ch[0] = cnt[3 * (size_t)v + 0];
            ch[1] = cnt[3 * (size_t)v + 1];
            ch[2] = cnt[3 * (size_t)v + 2];

            for (int r2 = 0; r2 < 3; ++r2) {
                int r1 = (3 - (w + r2) % 3) % 3;
                pairs += acc[r1] * ch[r2];
            }

            ll merged[3] = {0, 0, 0};
            for (int r2 = 0; r2 < 3; ++r2)
                merged[(r2 + w) % 3] += ch[r2];
            for (int r = 0; r < 3; ++r)
                acc[r] += merged[r];
        }
        cnt[3 * (size_t)u + 0] = acc[0];
        cnt[3 * (size_t)u + 1] = acc[1];
        cnt[3 * (size_t)u + 2] = acc[2];
    }

    ll num = (ll)n + 2LL * pairs;
    ll den = (ll)n * (ll)n;
    ll g = gcd_ll(num, den);
    printf("%lld/%lld\n", num / g, den / g);
    return 0;
}
