// UOJ #508 【JOISC2020】收获 (Harvest)
// Model
// -----
// Work in the frame that moves with the workers: workers are fixed at A, a
// tree moves counter-clockwise at speed 1 and meets people in decreasing-A
// order.  A tree that gives an apple to person x at time t is at position
// A[x]-C at time t+C, so its next receiver is the first person met counter-
// clockwise at/after that point.  Hence, independently of the tree,
//     nxt[x] = greatest A <= (A[x]-C mod L)   (wrap = last one)
//     w[x]   = C + ((A[x]-C) - A[nxt[x]]) mod L
// and every tree walks this functional graph forever.  Tree j first reaches
// s_j = pred(B_j) at time d_j = (B_j-A[s_j]) mod L, then hands out its k-th
// apple at cumulative time d_j + sum w.  Trees never interact.
//
// Functional graph = cycles + in-trees.
//  * non-cycle node v : a tree visits it at most once, so
//        #trees with start in subtree(v) and (d + s->v) <= T
//      = #trees with start in subtree(v) and A_j <= T + dist(v,root)
//    where A_j = d_j + dist(s_j,root) is the arrival time at the root.
//  * cycle node : visits are periodic with period D = cycle length.
//      first-lap arrivals are counted by a sweep in cycle order:
//        entry u with dis[u] <= dis[v] contributes iff A_j-dis[u] <= T-dis[v]
//      later laps (k>=1) are counted as sum_j max(0, floor((T'-B_j)/D)+1)
//      with T' = T-dis[v], B_j = A_j-dis[u]+D.  Writing T'=pD+q, B=beta*D+
//      gamma, that sum equals p*Cnt(p) - SumBeta(p) + #{beta<=p, gamma<=q},
//      so one offline sweep on (beta,gamma) answers every query.
// Total O((N+M+Q) log).
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;
typedef long long ll;
typedef __int128 lll;

struct BIT {
    int n;
    vector<int> t;
    void init(int n_) { n = n_; t.assign((size_t)n + 1, 0); }
    void add(int i) { for (++i; i <= n; i += i & -i) ++t[i]; }
    int sum(int i) const {              // prefix [0..i], i may be -1
        int s = 0;
        for (++i; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    int N, M; ll L, C;
    if (scanf("%d %d %lld %lld", &N, &M, &L, &C) != 4) return 0;
    if (N < 1 || N > 200000 || M < 1 || M > 200000) abort();
    if (L < 1 || L > 1000000000LL || C < 1 || C > 1000000000LL) abort();
    if ((ll)N + M > L) abort();
    vector<ll> A(N);
    for (int i = 0; i < N; i++) {
        if (scanf("%lld", &A[i]) != 1) return 0;
        if (A[i] < 0 || A[i] >= L) abort();
        if (i && !(A[i - 1] < A[i])) abort();
    }
    vector<ll> B(M);
    for (int i = 0; i < M; i++) {
        if (scanf("%lld", &B[i]) != 1) return 0;
        if (B[i] < 0 || B[i] >= L) abort();
        if (i && !(B[i - 1] < B[i])) abort();
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    if (Q < 1 || Q > 200000) abort();
    vector<int> qv(Q);
    vector<ll> qt(Q);
    for (int i = 0; i < Q; i++) {
        if (scanf("%d %lld", &qv[i], &qt[i]) != 2) return 0;
        if (qv[i] < 1 || qv[i] > N || qt[i] < 1 || qt[i] > 1000000000000000000LL) abort();
        --qv[i];
    }

    // ---- functional graph shared by all trees ----
    vector<int> nxt(N, 0);
    vector<ll> cost(N, 0);
    {
        ll cm = C % L;
        for (int i = 0; i < N; i++) {
            ll x = (A[i] - cm + L) % L;
            int y = int(upper_bound(A.begin(), A.end(), x) - A.begin()) - 1;
            if (y < 0) y = N - 1;
            nxt[i] = y;
            cost[i] = C + ((x - A[y] + L) % L);
        }
    }
    // peel the non-cycle (tree) nodes
    vector<int> indeg(N, 0);
    for (int i = 0; i < N; i++) ++indeg[nxt[i]];
    vector<char> onCycle(N, 1);
    vector<int> order;
    order.reserve(N);
    {
        vector<int> que;
        que.reserve(N);
        for (int i = 0; i < N; i++)
            if (!indeg[i]) que.push_back(i);
        for (size_t h = 0; h < que.size(); h++) {
            int v = que[h];
            onCycle[v] = 0;
            order.push_back(v);
            if (--indeg[nxt[v]] == 0) que.push_back(nxt[v]);
        }
    }
    // distance to the reached cycle node + that node
    vector<ll> dist(N, 0);
    vector<int> root(N, 0);
    for (int i = 0; i < N; i++)
        if (onCycle[i]) root[i] = i;
    for (int t = (int)order.size() - 1; t >= 0; t--) {
        int v = order[t];
        dist[v] = cost[v] + dist[nxt[v]];
        root[v] = onCycle[nxt[v]] ? nxt[v] : root[nxt[v]];
    }
    // Euler tour of the reversed forest (non-cycle nodes only)
    vector<vector<int> > ch(N);
    vector<int> roots;
    roots.reserve(N);
    for (int v = 0; v < N; v++) {
        if (onCycle[v]) continue;
        ch[nxt[v]].push_back(v);
        if (onCycle[nxt[v]]) roots.push_back(v);
    }
    vector<int> tin(N, -1), tout(N, -1), itptr(N, 0);
    {
        int timer = 0;
        vector<int> stk;
        for (size_t r0 = 0; r0 < roots.size(); r0++) {
            int r = roots[r0];
            tin[r] = timer++;
            stk.push_back(r);
            while (!stk.empty()) {
                int v = stk.back();
                if (itptr[v] < (int)ch[v].size()) {
                    int u = ch[v][itptr[v]++];
                    tin[u] = timer++;
                    stk.push_back(u);
                } else {
                    tout[v] = timer - 1;
                    stk.pop_back();
                }
            }
        }
    }
    // cycles, in nxt order
    vector<int> cid(N, -1), cpos(N, 0);
    vector<ll> cdis(N, 0);
    vector<vector<int> > cyc;
    vector<ll> cycD;
    for (int i = 0; i < N; i++) {
        if (!onCycle[i] || cid[i] >= 0) continue;
        int c = (int)cyc.size();
        cyc.push_back(vector<int>());
        cycD.push_back(0);
        ll d = 0;
        int v = i;
        do {
            cid[v] = c;
            cpos[v] = (int)cyc[c].size();
            cyc[c].push_back(v);
            cdis[v] = d;
            d += cost[v];
            v = nxt[v];
        } while (v != i);
        cycD[c] = d;
    }
    int K = (int)cyc.size();

    // ---- trees: where does each one start, when does it reach the root ----
    vector<pair<ll, int> > tpts;   // (A_j, euler position of start) for tree part
    tpts.reserve(M);
    vector<vector<pair<ll, ll> > > ctrees(K);   // per cycle: (dis[entry], A_j)
    {
        int ptr = 0;
        for (int j = 0; j < M; j++) {
            while (ptr < N && A[ptr] < B[j]) ++ptr;
            int s = (ptr - 1 + N) % N;
            ll d = (B[j] - A[s] + L) % L;
            ll Aj = d + dist[s];
            if (onCycle[s]) {
                ctrees[cid[s]].push_back(make_pair(cdis[s], Aj));
            } else {
                int e = root[s];
                tpts.push_back(make_pair(Aj, tin[s]));
                ctrees[cid[e]].push_back(make_pair(cdis[e], Aj));
            }
        }
    }

    // ---- queries ----
    struct TQ { ll thr; int l, r, id; };
    struct CQ { ll dis, T; int pos, id; };
    vector<TQ> tqs;
    tqs.reserve(Q);
    vector<vector<CQ> > cqs(K);
    for (int i = 0; i < Q; i++) {
        int v = qv[i];
        if (onCycle[v]) {
            CQ q;
            q.dis = cdis[v];
            q.T = qt[i];
            q.pos = cpos[v];
            q.id = i;
            cqs[cid[v]].push_back(q);
        } else {
            TQ q;
            q.thr = qt[i] + dist[v];
            q.l = tin[v];
            q.r = tout[v];
            q.id = i;
            tqs.push_back(q);
        }
    }
    vector<lll> ans(Q, 0);

    // ---- tree part ----
    if (!tqs.empty()) {
        sort(tpts.begin(), tpts.end());
        sort(tqs.begin(), tqs.end(), [](const TQ &a, const TQ &b) { return a.thr < b.thr; });
        int sz = 0;
        for (int v = 0; v < N; v++)
            if (!onCycle[v]) ++sz;
        BIT bit;
        bit.init(sz + 1);
        size_t p = 0;
        for (size_t i = 0; i < tqs.size(); i++) {
            const TQ &q = tqs[i];
            while (p < tpts.size() && tpts[p].first <= q.thr) {
                bit.add(tpts[p].second);
                ++p;
            }
            ans[q.id] += (lll)(bit.sum(q.r) - bit.sum(q.l - 1));
        }
    }

    // ---- cycle part ----
    for (int c = 0; c < K; c++) {
        ll D = cycD[c];
        int nt = (int)ctrees[c].size();
        int np = (int)cyc[c].size();
        // second sweep: first-lap arrivals at v from entries u with dis[u] <= dis[v]
        {
            vector<pair<ll, ll> > tk;   // (dis[entry], key = A_j - dis[entry])
            tk.reserve(nt);
            for (int i = 0; i < nt; i++)
                tk.push_back(make_pair(ctrees[c][i].first, ctrees[c][i].second - ctrees[c][i].first));
            sort(tk.begin(), tk.end());
            vector<ll> comp;
            comp.reserve(nt + cqs[c].size());
            for (int i = 0; i < nt; i++) comp.push_back(tk[i].second);
            for (size_t i = 0; i < cqs[c].size(); i++) comp.push_back(cqs[c][i].T - cqs[c][i].dis);
            sort(comp.begin(), comp.end());
            comp.erase(unique(comp.begin(), comp.end()), comp.end());
            BIT bit2;
            bit2.init((int)comp.size() + 1);
            vector<vector<int> > qAt(np);
            for (size_t i = 0; i < cqs[c].size(); i++) qAt[cqs[c][i].pos].push_back((int)i);
            size_t ti = 0;
            for (int t = 0; t < np; t++) {
                ll nd = cdis[cyc[c][t]];
                while (ti < tk.size() && tk[ti].first <= nd) {
                    int idx = int(lower_bound(comp.begin(), comp.end(), tk[ti].second) - comp.begin());
                    bit2.add(idx);
                    ++ti;
                }
                for (size_t ii = 0; ii < qAt[t].size(); ii++) {
                    const CQ &q = cqs[c][qAt[t][ii]];
                    ll th = q.T - q.dis;
                    int idx = int(upper_bound(comp.begin(), comp.end(), th) - comp.begin()) - 1;
                    ans[q.id] += (lll)(idx >= 0 ? bit2.sum(idx) : 0);
                }
            }
        }
        // first sweep: laps >= 1
        if (nt > 0) {
            vector<pair<ll, ll> > pts;   // (B, beta)
            pts.reserve(nt);
            for (int i = 0; i < nt; i++) {
                ll bv = ctrees[c][i].second - ctrees[c][i].first + D;
                pts.push_back(make_pair(bv, bv / D));
            }
            sort(pts.begin(), pts.end());
            vector<ll> Bs(nt);
            for (int i = 0; i < nt; i++) Bs[i] = pts[i].first;
            struct QQ { ll p, q; int id; };
            vector<QQ> qs;
            qs.reserve(cqs[c].size());
            vector<ll> comp;
            comp.reserve(2 * (size_t)cqs[c].size() + (size_t)nt);
            for (size_t i = 0; i < cqs[c].size(); i++) {
                ll tp = cqs[c][i].T - cqs[c][i].dis;
                if (tp < 0) continue;
                QQ x;
                x.p = tp / D;
                x.q = tp % D;
                x.id = cqs[c][i].id;
                qs.push_back(x);
                comp.push_back(x.q);
            }
            if (!qs.empty()) {
                for (int i = 0; i < nt; i++) comp.push_back(Bs[i] % D);
                sort(comp.begin(), comp.end());
                comp.erase(unique(comp.begin(), comp.end()), comp.end());
                sort(qs.begin(), qs.end(), [](const QQ &a, const QQ &b) { return a.p < b.p; });
                BIT bit3;
                bit3.init((int)comp.size() + 1);
                size_t pIns = 0, pCnt = 0;
                ll sumBeta = 0;
                for (size_t i = 0; i < qs.size(); i++) {
                    ll limIns = (qs[i].p + 1) * D;   // beta <= p
                    ll limCnt = qs[i].p * D;         // B < pD
                    while (pIns < (size_t)nt && Bs[pIns] < limIns) {
                        int idx = int(lower_bound(comp.begin(), comp.end(), Bs[pIns] % D) - comp.begin());
                        bit3.add(idx);
                        ++pIns;
                    }
                    while (pCnt < (size_t)nt && Bs[pCnt] < limCnt) {
                        sumBeta += pts[pCnt].second;
                        ++pCnt;
                    }
                    ll cnt = (ll)pCnt;
                    int idx = int(upper_bound(comp.begin(), comp.end(), qs[i].q) - comp.begin()) - 1;
                    ans[qs[i].id] += (lll)qs[i].p * cnt - (lll)sumBeta +
                                     (lll)(idx >= 0 ? bit3.sum(idx) : 0);
                }
            }
        }
    }
    for (int i = 0; i < Q; i++) printf("%lld\n", (ll)ans[i]);
    return 0;
}
