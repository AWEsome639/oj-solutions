// UOJ #592 新年的聚会  (interactive, function-style: implement solve(int n))
// Model: unknown graph G on n<=1000 vertices with m<=2000 edges.
// Query  meeting(S) == true  <=>  S is an independent set (no edge inside S).
// Return the full edge list.
//
// Algorithm
//   Phase 1: greedy first-fit partition of V into independent groups
//            G_0..G_{k-1}.  Group addition is tested by meeting(G_i + {v}).
//            Each failure at (v, G_i) certifies an edge from v into G_i, and
//            those certified edges are distinct for distinct (v,i) pairs, so
//            the number of failed tests is <= m.  Also k(k-1)/2 <= 2m, hence
//            k = O(sqrt(m)) ~ <= 90.
//   Phase 2: for every pair of groups (both independent) recursively split:
//            query A u B; if independent -> no edge between them; otherwise
//            halve the larger side and recurse.  Cost per edge is O(log n)
//            queries and the sizes of the queried sets form a geometric
//            series, so the total is ~ m*log n queries.
//
// Everything is read from the interaction only; no global state is guessed.
#include "meeting.h"

#include <vector>
#include <utility>
#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>

namespace uoj592 {

typedef std::vector<int> Vec;
typedef std::pair<int, int> PII;

// Recursively report every edge between the two independent sets a and b.
static void rec(const Vec &a, const Vec &b, std::vector<PII> &out) {
    if (a.empty() || b.empty()) return;
    Vec u;
    u.reserve(a.size() + b.size());
    u.insert(u.end(), a.begin(), a.end());
    u.insert(u.end(), b.begin(), b.end());
    if (meeting(u)) return;                    // no edge between a and b
    if (a.size() == 1 && b.size() == 1) {      // the only possible pair
        out.push_back(PII(a[0], b[0]));
        return;
    }
    if (a.size() * b.size() <= 4) {            // tiny node: test the pairs directly
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) {
                Vec t(2);
                t[0] = a[i]; t[1] = b[j];
                if (!meeting(t)) out.push_back(PII(a[i], b[j]));
            }
        return;
    }
    if (a.size() >= b.size()) {
        std::size_t h = a.size() / 2;
        Vec a1(a.begin(), a.begin() + (std::ptrdiff_t)h);
        Vec a2(a.begin() + (std::ptrdiff_t)h, a.end());
        rec(a1, b, out);
        rec(a2, b, out);
    } else {
        std::size_t h = b.size() / 2;
        Vec b1(b.begin(), b.begin() + (std::ptrdiff_t)h);
        Vec b2(b.begin() + (std::ptrdiff_t)h, b.end());
        rec(a, b1, out);
        rec(a, b2, out);
    }
}

} // namespace uoj592

std::vector<std::pair<int, int> > solve(int n) {
    using namespace uoj592;
    if (n <= 0) return std::vector<PII>();
    // ---- Phase 1: first-fit partition into independent sets ----
    std::vector<Vec> grp;
    grp.reserve(64);
    std::vector<std::size_t> ord;
    for (int v = 0; v < n; ++v) {
        bool placed = false;
        ord.resize(grp.size());
        for (std::size_t i = 0; i < grp.size(); ++i) ord[i] = i;
        std::sort(ord.begin(), ord.end(),
                  [&grp](std::size_t x, std::size_t y) { return grp[x].size() < grp[y].size(); });
        for (std::size_t oi = 0; oi < ord.size(); ++oi) {
            std::size_t i = ord[oi];
            Vec t = grp[i];
            t.push_back(v);
            if (meeting(t)) { grp[i].push_back(v); placed = true; break; }
        }
        if (!placed) { grp.push_back(Vec(1, v)); }
    }
    // ---- Phase 2: all edges between every pair of groups ----
    std::vector<PII> out;
    out.reserve(4096);
    for (std::size_t i = 0; i < grp.size(); ++i)
        for (std::size_t j = i + 1; j < grp.size(); ++j)
            rec(grp[i], grp[j], out);
    return out;
}
