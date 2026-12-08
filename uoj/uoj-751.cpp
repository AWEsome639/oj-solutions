// UOJ #751 【UNR #6】神隐 --- interaction
// solve(n) must return the n-1 edges of an unknown tree, using <= limit calls of
// query(vec): vec is a 0/1 vector of length n-1 over the (unknown) edge indices;
// the reply is the vertex partition of the forest made of the edges with vec=1.
//
// Model
//   Give edge e a distinct code c_e in {0,1}^q of weight exactly k=q/2, q minimal
//   with C(q,floor(q/2)) >= n-1 (q=14 for n<=2000, q=20 for n<=131072: always
//   <= the guaranteed limit).  Query i opens exactly the edges whose bit i is 1.
//   For vertices u,v let A(u,v) = #{i : u,v in one component}.  A(u,v) is the
//   weight of the AND of the codes on the tree path u..v.
//     * dist=1: A = weight(c_e) = k.
//     * dist>=2: AND of >=2 distinct weight-k codes is a proper subset => A <= k-1.
//   So A(u,v)=k  <=>  u,v adjacent.
//
// Leaf test (the key, gives an O(n q) peeling)
//   v is isolated in query i iff every edge incident to v has bit i = 0, i.e. v
//   lies in the zero set Z(c_e) of each incident code.  For deg(v)=1 that is
//   |Z| = q-k.  For deg(v)>=2 the intersection of >=2 *distinct* weight-k sets
//   inside [q] has size <= k-1 (two distinct equal-size sets cannot contain one
//   another).  Hence  iso(v) = q-k  <=>  deg(v) = 1, at every stage of peeling.
//
// Peeling: for a leaf v, iso set Z gives supp = [q]\Z, and any w with A(w,v)>=k
//   must satisfy w in cap_{i in supp} C_i(v); since A<=k that cap is a subset of
//   {v} u N(v) = {v,u}.  So the second element of the intersection is the
//   neighbour.  Candidates cached per component keep hub trees cheap; a failed
//   A-test just falls back to the (always correct) intersection.
#include "tree.h"

#include <vector>
#include <utility>
#include <algorithm>
#include <cstdint>
#include <cstdlib>

namespace {
typedef unsigned long long u64;

void collect_masks(int q, int k, std::vector<u64> &out) {   // Gosper
    out.clear();
    if (k < 0 || k > q) return;
    u64 x = ((1ULL << k) - 1ULL);
    const u64 lim = 1ULL << q;
    while (x < lim) {
        out.push_back(x);
        u64 low = x & (~x + 1ULL);
        u64 nxt = x + low;
        if (nxt >= lim) break;
        x = nxt | (((x ^ nxt) >> 2) / low);
    }
}

u64 rnd(u64 &s) { s ^= s >> 12; s ^= s << 25; s ^= s >> 27; return s * 2685821657736338717ULL; }
} // namespace

std::vector<std::pair<int, int> > solve(int n) {
    std::vector<std::pair<int, int> > ans;
    if (n <= 1) return ans;
    const int need = n - 1;

    int q = 0, k = 0;
    for (int t = 2; t <= 34; ++t) {
        int kk = t / 2;
        long long v = 1;
        bool big = false;
        for (int i = 1; i <= kk; ++i) {
            v = v * (t - kk + i) / i;
            if (v > 1000000000LL) { big = true; break; }
        }
        if (big || v >= need) { q = t; k = kk; break; }
    }
    if (q == 0) { q = 20; k = 10; }

    std::vector<u64> masks;
    collect_masks(q, k, masks);
    u64 seed = 0x9E3779B97F4A7C15ULL ^ ((u64)n * 1000003ULL) ^ (u64)need;
    for (int i = (int)masks.size() - 1; i > 0; --i) {
        int j = (int)(rnd(seed) % (u64)(i + 1));
        std::swap(masks[i], masks[j]);
    }
    std::vector<u64> code(need);
    for (int e = 0; e < need; ++e) code[e] = masks[e];

    // ---- ask the q questions, keep every partition ----
    std::vector<std::vector<int> > cid(q);                       // cid[i][v]
    std::vector<std::vector<std::vector<int> > > mem(q);         // members per component
    std::vector<int> vec(need);
    for (int i = 0; i < q; ++i) {
        for (int e = 0; e < need; ++e) vec[e] = (int)((code[e] >> i) & 1ULL);
        std::vector<std::vector<int> > res = query(vec);
        cid[i].assign(n, -1);
        mem[i].assign(res.size(), std::vector<int>());
        for (size_t c = 0; c < res.size(); ++c) {
            mem[i][c].swap(res[c]);
            for (size_t t = 0; t < mem[i][c].size(); ++t) cid[i][mem[i][c][t]] = (int)c;
        }
        for (int v = 0; v < n; ++v)
            if (cid[i][v] < 0) { cid[i][v] = (int)mem[i].size(); mem[i].push_back(std::vector<int>(1, v)); }
    }

    // alive bookkeeping
    std::vector<std::vector<int> > acnt(q);
    for (int i = 0; i < q; ++i) {
        acnt[i].assign(mem[i].size(), 0);
        for (size_t c = 0; c < mem[i].size(); ++c) acnt[i][c] = (int)mem[i][c].size();
    }
    std::vector<char> dead(n, 0);
    std::vector<int> iso(n, 0);
    std::vector<int> stk;
    for (int v = 0; v < n; ++v) {
        int t = 0;
        for (int i = 0; i < q; ++i) if (acnt[i][cid[i][v]] == 1) ++t;
        iso[v] = t;
        if (t == q - k) stk.push_back(v);
    }

    // candidate cache: per component a couple of recently found neighbours
    std::vector<std::vector<std::vector<int> > > cache(q);
    for (int i = 0; i < q; ++i) cache[i].assign(mem[i].size(), std::vector<int>());
    // extra candidates: recently resolved high-degree vertices
    std::vector<int> recent;
    const int RECENT = 12;

    int aliveTotal = n;

    while (!stk.empty() && aliveTotal > 1) {
        int v = stk.back(); stk.pop_back();
        if (dead[v] || iso[v] != q - k) continue;
        // supp = complement of the isolating coordinates
        u64 supp = 0;
        for (int i = 0; i < q; ++i) if (acnt[i][cid[i][v]] != 1) supp |= (1ULL << i);
        // smallest component among supp
        int i0 = -1, best = 0x7fffffff;
        for (int i = 0; i < q; ++i)
            if ((supp >> i) & 1ULL) {
                int s = acnt[i][cid[i][v]];
                if (s < best) { best = s; i0 = i; }
            }
        if (i0 < 0) continue;            // only possible when q-k == q, never here
        int u = -1;
        // (a) cached candidates, verified with the A-test (A>=k is a proof)
        {
            std::vector<int> *lists[2] = { &cache[i0][cid[i0][v]], &recent };
            for (int t = 0; t < 2 && u < 0; ++t) {
                std::vector<int> &cs = *lists[t];
                for (size_t z = 0; z < cs.size(); ++z) {
                    int w = cs[z];
                    if (w == v || dead[w]) continue;
                    int a = 0;
                    for (int i = 0; i < q; ++i) if (!dead[w] && cid[i][w] == cid[i][v]) ++a;
                    if (a >= k) { u = w; break; }
                }
            }
        }
        // (b) exact intersection: cap_{i in supp} C_i(v) \ {v}
        if (u < 0) {
            std::vector<int> &L = mem[i0][cid[i0][v]];
            for (size_t z = 0; z < L.size(); ++z) {
                int w = L[z];
                if (w == v || dead[w]) continue;
                bool ok = true;
                for (int i = 0; i < q && ok; ++i)
                    if (((supp >> i) & 1ULL) && cid[i][w] != cid[i][v]) ok = false;
                if (ok) { u = w; break; }
            }
        }
        if (u < 0) continue;             // should not happen
        ans.push_back(std::make_pair(v, u));
        // remember both as candidates of this component
        {
            std::vector<int> &c1 = cache[i0][cid[i0][v]];
            if (c1.size() < 3) c1.push_back(u);
            if ((int)recent.size() < RECENT) recent.push_back(u);
        }
        // remove v
        dead[v] = 1; --aliveTotal;
        for (int i = 0; i < q; ++i) {
            int c = cid[i][v];
            if (--acnt[i][c] == 1) {
                if (!dead[u] && cid[i][u] == c) { ++iso[u]; }
            }
        }
        if (!dead[u] && iso[u] == q - k) stk.push_back(u);
    }
    return ans;
}
