// LOJ 3030 "JOISC 2019 Day1" Examination
// For each query (X,Y,Z) count students i with
//     S_i >= X  and  T_i >= Y  and  S_i + T_i >= Z.
//
// Derivation
// ----------
// Case 1: X + Y >= Z.  Then S>=X, T>=Y already imply S+T >= Z, so the
//         answer is just count(S>=X, T>=Y).
// Case 2: X + Y < Z.  Split the answer set by whether S >= Z-Y:
//         A = { S >= Z-Y, T >= Y }         (Z-Y > X, so S>=X is free;
//                                           S+T >= Z is free because T>=Y)
//         B = { X <= S < Z-Y, T >= Z-S }   (here Z-S > Y, so T>=Y is free)
//         The two parts are disjoint and cover every valid student, so
//             answer = |A| + |B|.
//         |A| = count(S>=Z-Y, T>=Y).
//         For |B| note {X<=S<Z-Y} = {S>=X} \ {S>=Z-Y} and use W = S+T:
//             |B| = count(S>=X,   W>=Z) - count(S>=Z-Y, W>=Z).
//         (Both subtracted sets are legitimate because the removed one is
//          a subset of the one it is removed from.)
//
// So the whole problem reduces to 2D dominance counting on points (a,b):
//     count(a >= x and b >= y)
// for two fixed point sets: (S,T) and (S,S+T).  Offline: sort points by a
// descending, sort queries by x descending, add points as thresholds fall,
// and use a Fenwick tree over the compressed b values; a suffix count is
// "inserted - prefix(b<y)".
//
// Complexity: O((N+Q) log(N+Q)) time, O(N+Q) memory.

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

struct Fenwick {
    vector<int> t;
    int m;
    void init(int m_) {
        m = m_;
        t.assign((size_t)m + 1, 0);
    }
    void add(int i) {
        for (; i <= m; i += i & -i) t[i]++;
    }
    int prefix(int i) const {  // sum on [1..i]
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[(size_t)i];
        return s;
    }
};

// pts: point set, qs: thresholds.  res[k] = # { p : p.a >= qs[k].a and
// p.b >= qs[k].b }.
static vector<int> dominance(const vector<pair<ll, ll> > &pts,
                             const vector<pair<ll, ll> > &qs) {
    int np = (int)pts.size(), nq = (int)qs.size();
    vector<ll> ys((size_t)np);
    for (int i = 0; i < np; i++) ys[(size_t)i] = pts[(size_t)i].second;
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    vector<int> op((size_t)np);
    for (int i = 0; i < np; i++) op[(size_t)i] = i;
    sort(op.begin(), op.end(), [&](int i, int j) {
        return pts[(size_t)i].first > pts[(size_t)j].first;
    });

    vector<int> oq((size_t)nq);
    for (int i = 0; i < nq; i++) oq[(size_t)i] = i;
    sort(oq.begin(), oq.end(), [&](int i, int j) {
        return qs[(size_t)i].first > qs[(size_t)j].first;
    });

    Fenwick fw;
    fw.init((int)ys.size());
    vector<int> res((size_t)nq, 0);
    int p = 0, inserted = 0;
    for (int k = 0; k < nq; k++) {
        int qi = oq[(size_t)k];
        ll x = qs[(size_t)qi].first;
        while (p < np && pts[(size_t)op[(size_t)p]].first >= x) {
            ll b = pts[(size_t)op[(size_t)p]].second;
            int idx = (int)(lower_bound(ys.begin(), ys.end(), b) - ys.begin()) + 1;
            fw.add(idx);
            p++;
            inserted++;
        }
        ll y = qs[(size_t)qi].second;
        int less = (int)(lower_bound(ys.begin(), ys.end(), y) - ys.begin());
        res[(size_t)qi] = inserted - fw.prefix(less);
    }
    return res;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;

    vector<ll> S((size_t)n), T((size_t)n), W((size_t)n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &S[(size_t)i], &T[(size_t)i]);
        W[(size_t)i] = S[(size_t)i] + T[(size_t)i];
    }

    vector<ll> X((size_t)q), Y((size_t)q), Z((size_t)q);
    for (int j = 0; j < q; j++) {
        scanf("%lld %lld %lld", &X[(size_t)j], &Y[(size_t)j], &Z[(size_t)j]);
    }

    vector<pair<ll, ll> > ptST((size_t)n), ptSW((size_t)n);
    for (int i = 0; i < n; i++) {
        ptST[(size_t)i] = make_pair(S[(size_t)i], T[(size_t)i]);
        ptSW[(size_t)i] = make_pair(S[(size_t)i], W[(size_t)i]);
    }

    // Query batch 1 (one per original query):
    //   easy case  -> count(S>=X,   T>=Y)
    //   hard case  -> count(S>=Z-Y, T>=Y) = |A|
    vector<char> easy((size_t)q, 0);
    vector<pair<ll, ll> > qs1((size_t)q);
    for (int j = 0; j < q; j++) {
        if (X[(size_t)j] + Y[(size_t)j] >= Z[(size_t)j]) {
            easy[(size_t)j] = 1;
            qs1[(size_t)j] = make_pair(X[(size_t)j], Y[(size_t)j]);
        } else {
            qs1[(size_t)j] = make_pair(Z[(size_t)j] - Y[(size_t)j], Y[(size_t)j]);
        }
    }
    vector<int> r1 = dominance(ptST, qs1);

    // Query batches 2 and 3 (hard case only): the two terms of |B|.
    vector<pair<ll, ll> > qs2, qs3;
    vector<int> which;
    for (int j = 0; j < q; j++) {
        if (easy[(size_t)j]) continue;
        which.push_back(j);
        qs2.push_back(make_pair(X[(size_t)j], Z[(size_t)j]));
        qs3.push_back(make_pair(Z[(size_t)j] - Y[(size_t)j], Z[(size_t)j]));
    }
    vector<int> r2 = dominance(ptSW, qs2);
    vector<int> r3 = dominance(ptSW, qs3);

    size_t k = 0;
    for (int j = 0; j < q; j++) {
        if (easy[(size_t)j]) {
            printf("%d\n", r1[(size_t)j]);
        } else {
            int v = r1[(size_t)j] + r2[k] - r3[k];
            printf("%d\n", v);
            k++;
        }
    }
    return 0;
}
