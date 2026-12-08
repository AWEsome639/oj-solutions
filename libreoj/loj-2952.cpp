// LibreOJ #2952 "NOIP2018" Track Construction (displayId = 2952, API id = 2952)
//
// Problem.  A weighted tree with n nodes (n <= 50000).  Build exactly m
// edge-disjoint simple paths ("tracks").  Maximize the length of the shortest
// track.
//
// ---------------------------------------------------------------------------
// 1. Binary search on the answer L.
// For a fixed L, greedily decide whether at least m edge-disjoint paths of
// length >= L exist.
//
// 2. Greedy check, rooted tree, bottom-up.
// For a node u, every child v contributes one "open chain": the longest chain
// that starts at v and goes down into v's subtree, plus the edge (u,v).
// All other chains in v's subtree have already been paired into finished
// tracks (or were discarded) when v was processed.
//
// At u, let the multiset of child chain lengths be C.  We pair chains inside C
// while their sum is >= L; every pair is one finished track.  At most one
// unpaired chain is passed to u's parent, so we keep the longest unpaired one
// as dp[u].  Chains that cannot be paired and are not the longest unmatched
// one are dead: they can never reach the rest of the tree.
//
// The pairing is greedy: take the shortest remaining chain x, and pair it with
// the shortest remaining chain y with x + y >= L.  If no such y exists, x
// cannot be paired with anything (the largest remaining chain is too short),
// so x is unmatched.  This greedy maximizes the number of pairs and, among all
// maximum pairings, maximizes the longest unmatched chain.  (Exchange
// argument: the smallest chain must either stay unmatched or be matched; if it
// is matched, matching it to the smallest possible partner can only leave
// larger chains free, which is never worse.)
//
// 3. If the total number of finished tracks over the whole tree is >= m, L is
// feasible.  Binary search the largest feasible L.
//
// Complexity: O(n log n log W) per full binary search, W = sum of edge lengths
// divided by m; memory O(n).
//
// Note: this problem uses file IO (track.in / track.out).

#include <cstdio>
#include <vector>
#include <set>
#include <utility>

const int MAXN = 50005;

int n, m;
std::vector<std::pair<int, int> > adj[MAXN];
int parentNode[MAXN];
std::vector<int> order;
long long down[MAXN];

bool feasible(long long limit) {
    long long tracks = 0;
    for (int idx = n - 1; idx >= 0; --idx) {
        const int u = order[idx];
        std::multiset<long long> chains;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            const int v = adj[u][k].first;
            if (parentNode[v] == u) {
                chains.insert(down[v] + adj[u][k].second);
            }
        }
        // Any chain that is already long enough is a finished track on its
        // own (it ends at u).  Count it and remove it before pairing: pairing
        // such a chain with a shorter one would waste the shorter chain, while
        // counting the long one alone leaves the shorter one available.
        while (!chains.empty()) {
            std::multiset<long long>::iterator last = chains.end();
            --last;
            if (*last < limit) break;
            chains.erase(last);
            ++tracks;
        }

        long long longestLeft = 0;
        while (!chains.empty()) {
            std::multiset<long long>::iterator it = chains.begin();
            const long long x = *it;
            std::multiset<long long>::iterator jt = chains.lower_bound(limit - x);
            if (jt == chains.end()) {
                if (x > longestLeft) longestLeft = x;
                chains.erase(it);
            } else if (jt == it) {
                std::multiset<long long>::iterator kt = jt;
                ++kt;
                if (kt == chains.end()) {
                    if (x > longestLeft) longestLeft = x;
                    chains.erase(it);
                } else {
                    chains.erase(kt);
                    chains.erase(it);
                    ++tracks;
                }
            } else {
                chains.erase(jt);
                chains.erase(it);
                ++tracks;
            }
        }
        down[u] = longestLeft;
        if (tracks >= m) return true;
    }
    return tracks >= m;
}

int main() {
    freopen("track.in", "r", stdin);
    freopen("track.out", "w", stdout);

    if (scanf("%d %d", &n, &m) != 2) return 0;
    long long total = 0;
    for (int i = 1; i < n; ++i) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        adj[a].push_back(std::make_pair(b, w));
        adj[b].push_back(std::make_pair(a, w));
        total += w;
    }

    order.reserve(n);
    order.push_back(1);
    parentNode[1] = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        const int u = order[i];
        for (size_t k = 0; k < adj[u].size(); ++k) {
            const int v = adj[u][k].first;
            if (v == parentNode[u]) continue;
            parentNode[v] = u;
            order.push_back(v);
        }
    }

    long long lo = 0, hi = (m > 0) ? total / m : 0;
    while (lo < hi) {
        const long long mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
