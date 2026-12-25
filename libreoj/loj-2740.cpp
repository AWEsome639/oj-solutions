#include <bits/stdc++.h>
using namespace std;

// LOJ 2740 / JOISC 2016 Day 4 T3 "最悪の記者 2" (Worst Reporter 2)
//
// Two rankings of N contestants:
//   after 2 hours: rank i (1..N) has country A[i] and score B[i] (B strictly decreasing)
//   at the end:    rank j (1..N) has country C[j] and score D[j] (D strictly decreasing)
// We may change as few country labels among all A and C as possible so that there is a
// permutation x with A[i] == C[x[i]] and B[i] <= D[x[i]] for every i.
//
// For a fixed pairing permutation x, a pair (A[i], C[x[i]]) costs 0 edits if the two
// countries are equal, otherwise 1 edit (change either label of the pair).  Pairs are
// disjoint, so total edits = number of mismatched pairs = N - (# equal-country pairs).
// Hence maximize the number of matched same-country pairs that can be extended to a
// score-feasible perfect matching.
//
// Feasibility characterization:
// Build a sequence of 2N events sorted by score ascending; a 2h contestant is +1 and a
// final contestant is -1, and when scores are equal the 2h contestant comes first
// (because B <= D allows equality).  A score-feasible perfect pairing exists iff every
// prefix sum of this sequence is nonnegative (standard bracket matching: the final
// contestants are matched to earlier/equal 2h contestants).
//
// Greedy (editorial of LOJ 2740 / luogu P14404):
// Scan final contestants in increasing order of D.  For the current final contestant j,
// among all currently unpaired 2h contestants of the same country with B <= D[j], take
// the one with the largest B.  Temporarily remove both events from the bracket sequence
// (set their values to 0).  If the remaining sequence still has all prefix sums >= 0,
// accept this same-country pair; otherwise restore both events and reject it.
// Every accepted pair increases the max number of preserved same-country pairs by one.
// A segment tree maintains the total sum and minimum prefix sum under point updates.
//
// Complexity: O(N log N) time, O(N) memory.

struct SegTree {
    int n;
    vector<int> sum, mn;
    SegTree(const vector<int>& a) {
        n = (int)a.size() - 1; // a is 1-indexed
        sum.assign(4 * n + 4, 0);
        mn.assign(4 * n + 4, 0);
        build(1, 1, n, a);
    }
    void build(int node, int l, int r, const vector<int>& a) {
        if (l == r) { sum[node] = mn[node] = a[l]; return; }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        pull(node);
    }
    void pull(int node) {
        int lc = node << 1, rc = lc | 1;
        sum[node] = sum[lc] + sum[rc];
        mn[node] = min(mn[lc], sum[lc] + mn[rc]);
    }
    void setValue(int pos, int val) { update(1, 1, n, pos, val); }
    void update(int node, int l, int r, int pos, int val) {
        if (l == r) { sum[node] = mn[node] = val; return; }
        int mid = (l + r) >> 1;
        if (pos <= mid) update(node << 1, l, mid, pos, val);
        else update(node << 1 | 1, mid + 1, r, pos, val);
        pull(node);
    }
    bool valid() const { return mn[1] >= 0; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N + 1), C(N + 1);
    vector<long long> B(N + 1), D(N + 1);
    for (int i = 1; i <= N; ++i) cin >> A[i] >> B[i];
    for (int j = 1; j <= N; ++j) cin >> C[j] >> D[j];

    struct Event { long long score; int type; int idx; }; // type 0: 2h (+1), 1: final (-1)
    vector<Event> ev;
    ev.reserve(2 * N);
    for (int i = 1; i <= N; ++i) ev.push_back({B[i], 0, i});
    for (int j = 1; j <= N; ++j) ev.push_back({D[j], 1, j});
    sort(ev.begin(), ev.end(), [](const Event& x, const Event& y) {
        if (x.score != y.score) return x.score < y.score;
        return x.type < y.type; // 2h before final on ties: equality B == D is allowed
    });

    vector<int> posA(N + 1), posF(N + 1), seq(2 * N + 1);
    for (int p = 1; p <= 2 * N; ++p) {
        const Event& e = ev[p - 1];
        seq[p] = (e.type == 0 ? 1 : -1);
        if (e.type == 0) posA[e.idx] = p;
        else posF[e.idx] = p;
    }

    vector< set<pair<long long, int>> > byCountry(N + 2);
    for (int i = 1; i <= N; ++i) byCountry[A[i]].insert({B[i], i});

    SegTree st(seq);
    int matched = 0;

    // D is strictly decreasing, so scanning j = N..1 visits final contestants by
    // nondecreasing score.
    for (int j = N; j >= 1; --j) {
        auto& s = byCountry[C[j]];
        // Largest B <= D[j] (tie on B impossible; INT_MAX makes upper_bound skip all
        // pairs with score == D[j]).
        auto it = s.upper_bound({D[j], INT_MAX});
        if (it == s.begin()) continue; // no same-country 2h contestant affordable
        --it;
        long long bScore = it->first;
        int i = it->second;
        s.erase(it);

        // Temporarily pair (i, j): remove both events from the bracket sequence.
        st.setValue(posA[i], 0);
        st.setValue(posF[j], 0);
        if (st.valid()) {
            ++matched;
        } else {
            // Reject: restore the bracket sequence and put candidate back.
            st.setValue(posA[i], 1);
            st.setValue(posF[j], -1);
            s.insert({bScore, i});
        }
    }

    cout << N - matched << '\n';
    return 0;
}
