// LOJ 2877 - "JOISC 2014 Day2" Making Friends
// Solution: DSU with per-block out-edge lists.
//
// Model.  A meeting on mediator x is possible for every pair (p,q) of
// *current* out-neighbours of x, and it adds p->q and q->p.  Hence the
// process is the closure of the initial directed graph under the rule
//   R(x): all current out-neighbours of x are mutually connected
//         (both directions).
//
// Claim 1.  In the final graph, define a "block" as a maximal set of
// countries that are pairwise connected in both directions (friends).
// Two distinct blocks share no added edges, and a block of size s
// contains exactly s*(s-1) directed edges (all ordered pairs).
//
// Claim 2.  If a block B has |B| >= 2, then for every x in B every
// *original* out-neighbour y of x also lies in B.
//   Proof.  Choose z in B with z != x.  Because B is a clique of
//   friends, the current graph contains x->z.  x->y is original, so it
//   is current too.  Applying rule R(x) to the pair (y,z) adds both
//   directions between y and z, i.e. y joins the block of z, which is B.
//
// Claim 3.  A partition is the fixed point of the closure (and therefore
// the answer) iff
//   (a) for every x whose block is a singleton {x}, all original
//       out-neighbours of x lie in one single block;
//   (b) for every x in a block B with |B| >= 2, all original
//       out-neighbours of x lie in B.
//   Proof of "only if": (b) is Claim 2; (a) holds because otherwise
//   rule R(x) would add an edge between two blocks.  Proof of "if":
//   inside every block we already have both directions for all pairs,
//   and every current out-neighbour of every x is inside the block that
//   contains all original out-neighbours of x; by (a)/(b) that block is
//   the same for all of them, so R can never join two distinct blocks.
//
// Algorithm.  Maintain a DSU of blocks.  For each block root r keep
// adj[r] = multiset union of the *original* out-edge lists of its
// members.  A block is processed as follows.
//   * |B| == 1, B = {x}: merge all blocks that occur in adj[x] into one
//     block (all out-neighbours of x become friends).
//   * |B| >= 2: absorb every element of adj[B] into B (Claim 2); each
//     absorbed member appends its own out-list to the block, so the
//     loop continues until adj[B] is empty.
// Every merge appends the smaller adjacency list to the larger one
// (small-to-large on the block sizes), so each original edge entry is
// moved O(log N) times: O((N+M) log N) time, O(N+M) memory.
//
// A work queue is needed because a merge can enable new applications of
// the rules for the merged block; every block that becomes non-singleton
// is pushed once more.
//
// Answer.  sum over blocks of s*(s-1), plus every original edge whose
// endpoints ended up in two *different* blocks (those edges survive and
// are not part of any full block).
//
// Why "maximum": adding an edge only makes the premise of the rule
// stronger, so the closure contains every edge that any sequence of
// meetings can ever produce; the iteration above produces exactly that
// least fixed point.  (No greedy choice is involved.)
//
// Notes checked against the judge configuration:
//   * standard input / output, no freopen (judgeInfo has no fileIo),
//   * no special judge, single integer output,
//   * 1 <= N <= 100000, 1 <= M <= 200000, answer fits in 64 bits
//     (at most N*(N-1) = 9.9999e9).
//
// Tested: official sample, exhaustive check on all directed graphs with
// N <= 4, randomized stress against a literal simulation, sanitizers.

#include <cstdio>
#include <vector>
#include <queue>

using namespace std;

static const int MAXN = 100000 + 5;

int par[MAXN];
int sz[MAXN];
bool done_[MAXN];
vector<int> adj[MAXN];

int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

// Merge the blocks of a and b; returns the new root.  The larger block
// keeps its adjacency vector and the smaller one is appended to it.
int unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return a;
    if (sz[a] < sz[b]) {
        int t = a;
        a = b;
        b = t;
    }
    par[b] = a;
    sz[a] += sz[b];
    adj[a].insert(adj[a].end(), adj[b].begin(), adj[b].end());
    vector<int>().swap(adj[b]);
    return a;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        par[i] = i;
        sz[i] = 1;
        done_[i] = false;
    }

    vector<int> ea(m), eb(m);
    for (int i = 0; i < m; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        ea[i] = a;
        eb[i] = b;
        adj[a].push_back(b);
    }

    deque<int> q;
    for (int i = 1; i <= n; ++i) q.push_back(i);

    while (!q.empty()) {
        int x = q.front();
        q.pop_front();
        int r = findRoot(x);

        if (sz[r] == 1) {
            // Rule (a).  A singleton is examined once: later it either
            // stays a singleton (nothing changes) or joins a block, and
            // that block then absorbs its out-list by rule (b).
            if (done_[r]) continue;
            done_[r] = true;
            if (adj[r].empty()) continue;

            int base = findRoot(adj[r][0]);
            for (size_t i = 1; i < adj[r].size(); ++i) {
                int rv = findRoot(adj[r][i]);
                if (rv != base) base = unite(base, rv);
            }
            base = findRoot(base);
            if (sz[base] > 1) q.push_back(base);
        } else {
            // Rule (b): absorb the whole out-list of the block.
            while (!adj[r].empty()) {
                int v = adj[r].back();
                adj[r].pop_back();
                int rv = findRoot(v);
                if (rv != r) r = unite(r, rv);
            }
        }
    }

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (findRoot(i) == i) {
            ans += 1LL * sz[i] * (sz[i] - 1);
        }
    }
    long long internal = 0;
    for (int i = 0; i < m; ++i) {
        if (findRoot(ea[i]) == findRoot(eb[i])) ++internal;
    }
    ans += (long long)m - internal;

    printf("%lld\n", ans);
    return 0;
}
