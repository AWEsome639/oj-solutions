#include <bits/stdc++.h>
using namespace std;

/*
  LOJ #3746  (COCI 2015/2016 Contest 1, task UZASTOPNI)
  Count distinct joke SETS (value intervals), not node sets.

  For an invited node u with value v = V[u]:
    * all values in S n subtree(u) form a consecutive interval [l, r] containing v
    * a child c with V[c] < v may only contribute a block [a,b] with b <= v-1
      (any block containing V[c] and v would duplicate v) -> lower group
    * a child c with V[c] > v may only contribute a block [a,b] with a >= v+1 -> upper group
    * a child c with V[c] == v can never be invited (duplicate joke)
  The two groups are disjoint, so lower tiling and upper tiling are independent:
      achievable intervals of u = { [l,r] : l in LOW[u], r in HIGH[u] }
  Hence answer = |LOW[root]| * |HIGH[root]|.

  LOW[u] = { l : [l, v-1] can be exactly tiled by blocks [a,b], a in LOW[c], b in HIGH[c] }
  computed by a right-to-left reachability DP.  HIGH is the mirror image; instead of
  duplicating the code we mirror the values (x -> 101-x) and reuse the same routine.
*/

static const int MAXV = 100;
typedef bitset<MAXV + 2> Mask;

static int N;
static vector<int> V;
static vector<vector<int> > ch;
static vector<Mask> lowOrig, lowMir;   // LOW on original values / LOW on mirrored values

static Mask mirrorMask(const Mask &m) {
    Mask r;
    for (int x = 1; x <= MAXV; ++x)
        if (m.test(x)) r.set(MAXV + 1 - x);
    return r;
}

/* v = value of the node; lowch = children with value < v (in the current value space);
   clow[i] = LOW of child i, chigh[i] = HIGH of child i.
   Returns the set of l such that [l, v-1] is exactly tileable. */
static Mask computeLow(int v, const vector<int> &lowch,
                       const vector<Mask> &clow, const vector<Mask> &chigh) {
    int n = (int)lowch.size();
    // canF[e] == true  <=>  [e+1, v-1] is exactly tileable (e in 0..v-1)
    vector<char> canF(v, 0);
    canF[v - 1] = 1;
    // maxB[i] = max { b in HIGH[child i] : b <= v-1 and canF[b] } (or -1)
    vector<int> maxB(n, -1);
    for (int i = 0; i < n; ++i)
        if (chigh[i].test(v - 1)) maxB[i] = v - 1;
    for (int e = v - 1; e >= 1; --e) {
        // block [e, b] with b >= e must start here
        bool ok = false;
        for (int i = 0; i < n; ++i)
            if (clow[i].test(e) && maxB[i] >= e) { ok = true; break; }
        canF[e - 1] = ok ? 1 : 0;
        if (ok)
            for (int i = 0; i < n; ++i)
                if (chigh[i].test(e - 1) && maxB[i] < e - 1) maxB[i] = e - 1;
    }
    Mask m;
    for (int l = 1; l <= v; ++l) if (canF[l - 1]) m.set(l);
    return m;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    V.assign(N + 1, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &V[i]);
    ch.assign(N + 1, vector<int>());
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        ch[a].push_back(b);
    }
    lowOrig.assign(N + 1, Mask());
    lowMir.assign(N + 1, Mask());

    // iterative postorder from root 1
    vector<int> order;
    order.reserve(N);
    vector<int> stk;
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < ch[u].size(); ++i) stk.push_back(ch[u][i]);
    }

    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx], v = V[u];

        vector<int> lowch;
        vector<Mask> clow, chigh;
        for (size_t i = 0; i < ch[u].size(); ++i) {
            int c = ch[u][i];
            if (V[c] < v) {
                lowch.push_back(c);
                clow.push_back(lowOrig[c]);
                chigh.push_back(mirrorMask(lowMir[c]));   // HIGH[c] = mirror(LOW_mirrored[c])
            }
        }
        lowOrig[u] = computeLow(v, lowch, clow, chigh);

        int w = MAXV + 1 - v;                              // mirrored value
        vector<int> upch;
        vector<Mask> clow2, chigh2;
        for (size_t i = 0; i < ch[u].size(); ++i) {
            int c = ch[u][i];
            if (V[c] > v) {                                // upper children = mirrored lower
                upch.push_back(c);
                clow2.push_back(lowMir[c]);
                chigh2.push_back(mirrorMask(lowOrig[c]));
            }
        }
        lowMir[u] = computeLow(w, upch, clow2, chigh2);
    }

    long long ans = (long long)lowOrig[1].count() * (long long)lowMir[1].count();
    printf("%lld\n", ans);
    return 0;
}
