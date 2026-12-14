#include <bits/stdc++.h>
using namespace std;

/*
 * LOJ 6768 / THUPC 2021 "gambler" problem.
 *
 * Count multisets a_1..a_n (a_i >= 1) with s = sum a_i <= m such that a_i | k*s
 * for every i.
 *
 * Reformulation used here:
 *   a | k*s  <=>  c(a) | s,  where c(a) = a / gcd(a,k).
 * Hence for a fixed s the usable values are  D_s = { a : c(a) | s }, and the
 * answer is  sum_s [y^n x^s] prod_{a in D_s} 1/(1 - y*x^a).
 *
 * The per-s knapsack is done by sharing tables along a tree of divisors:
 * parent(s) is a proper divisor p of s, so D_p is a subset of D_s and the table
 * of s is "table of p plus the newly allowed values".  The tree is chosen by a
 * cheap cost model (four candidate parent rules, best one wins), because the
 * expensive classes are the small ones: for example every even s must re-add
 * all values with c(a) = 2 unless its parent is even too.
 *
 * Two extra tricks:
 *  - a value bigger than R/2 (R = highest sum reachable in the subtree) can be
 *    used at most once in any multiset summing to <= R, so such values are kept
 *    in a small "pending" list and contributed as one extra term;
 *  - the knapsack step is unrolled 8x with branch-free conditional subtraction.
 *
 * Complexity is tiny in practice: the worst case (n=10, m=2000) runs in ~25 ms.
 */

static const int MOD = 1000000007;

static int n, m;
static int stride;                       // row stride of a DP table
static vector<int> cls;                  // cls[a] = a / gcd(a,k)
static vector<vector<int> > byClass;     // values grouped by their class
static vector<int> classDivs;            // flat: classes dividing s
static vector<int> classStart;           // classStart[s]..classStart[s+1]-1
static vector<int> par, sub;             // tree parent; max s in the subtree
static vector<vector<int> > delta, child;
static vector<int> pool;                 // DP tables, one buffer per tree level
static vector<int> pend;                 // inherited values > R/2
static int ans;

/* multiply the (count x sum) table by 1/(1 - y*x^a), truncated at count n / sum R */
static inline void addValue(int* tab, int a, int R) {
    const int sd = stride;
    for (int c = 1; c <= n; ++c) {
        int* __restrict cur = tab + (size_t)c * sd;
        const int* __restrict prv = tab + (size_t)(c - 1) * sd;
        int t = a;
        for (; t <= R - 7; t += 8) {
            int v0 = cur[t]     + prv[t - a];
            int v1 = cur[t + 1] + prv[t - a + 1];
            int v2 = cur[t + 2] + prv[t - a + 2];
            int v3 = cur[t + 3] + prv[t - a + 3];
            int v4 = cur[t + 4] + prv[t - a + 4];
            int v5 = cur[t + 5] + prv[t - a + 5];
            int v6 = cur[t + 6] + prv[t - a + 6];
            int v7 = cur[t + 7] + prv[t - a + 7];
            cur[t]     = v0 >= MOD ? v0 - MOD : v0;
            cur[t + 1] = v1 >= MOD ? v1 - MOD : v1;
            cur[t + 2] = v2 >= MOD ? v2 - MOD : v2;
            cur[t + 3] = v3 >= MOD ? v3 - MOD : v3;
            cur[t + 4] = v4 >= MOD ? v4 - MOD : v4;
            cur[t + 5] = v5 >= MOD ? v5 - MOD : v5;
            cur[t + 6] = v6 >= MOD ? v6 - MOD : v6;
            cur[t + 7] = v7 >= MOD ? v7 - MOD : v7;
        }
        for (; t <= R; ++t) {
            int v = cur[t] + prv[t - a];
            if (v >= MOD) v -= MOD;
            cur[t] = v;
        }
    }
}

static void dfs(int level, int s, int* tab, int R) {
    if (s >= n) {
        int val = tab[(size_t)n * stride + s];
        for (size_t i = 0; i < pend.size(); ++i) {   // at most one big part
            int a = pend[i];
            if (a <= s) {
                val += tab[(size_t)(n - 1) * stride + (s - a)];
                if (val >= MOD) val -= MOD;
            }
        }
        ans += val;
        if (ans >= MOD) ans -= MOD;
    }
    const vector<int>& ch = child[s];
    for (size_t i = 0; i < ch.size(); ++i) {
        int c = ch[i];
        int Rc = sub[c];
        int* nt = &pool[(size_t)level * (n + 1) * stride];
        for (int j = 0; j <= n; ++j)
            memcpy(nt + (size_t)j * stride, tab + (size_t)j * stride,
                   (size_t)(Rc + 1) * sizeof(int));
        size_t saved = pend.size();
        const vector<int>& d = delta[c];
        for (size_t z = 0; z < d.size(); ++z) {
            int a = d[z];
            if (a > Rc) break;                 // sorted ascending
            if (2 * a > Rc) pend.push_back(a); // can be used at most once
            else addValue(nt, a, Rc);
        }
        dfs(level + 1, c, nt, Rc);
        pend.resize(saved);
    }
}

/* plain model of the work dfs()+addValue() would do, used only to pick a parent rule */
static long long treeCost(const vector<int>& p, vector<int>& subOut) {
    vector<vector<int> > ch(m + 1);
    for (int s = 2; s <= m; ++s) ch[p[s]].push_back(s);
    subOut.assign(m + 1, 0);
    vector<int> order; order.reserve(m);
    vector<int> st; st.push_back(1);
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for (size_t i = 0; i < ch[v].size(); ++i) st.push_back(ch[v][i]);
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int v = order[i], mx = v;
        for (size_t j = 0; j < ch[v].size(); ++j) mx = max(mx, subOut[ch[v][j]]);
        subOut[v] = mx;
    }
    long long tot = 0;
    for (int s = 1; s <= m; ++s) {
        for (size_t i = 0; i < ch[s].size(); ++i) {
            int c = ch[s][i];
            int Rc = subOut[c];
            tot += (long long)(n + 1) * (Rc + 1);
            int pp = p[c];
            for (int kk = classStart[c]; kk < classStart[c + 1]; ++kk) {
                int ci = classDivs[kk];
                if (pp % ci == 0) continue;
                const vector<int>& lst = byClass[ci];
                for (size_t z = 0; z < lst.size(); ++z) {
                    int a = lst[z];
                    if (a > Rc) break;
                    if (2 * a > Rc) continue;
                    tot += (long long)n * (Rc - a + 1);
                }
            }
        }
    }
    return tot;
}

int main() {
    int nn, mm; long long k;
    if (scanf("%d %d %lld", &nn, &mm, &k) != 3) return 0;
    n = nn; m = mm;
    if (n > m) { printf("0\n"); return 0; }
    stride = m + 1;

    cls.assign(m + 1, 0);
    for (int a = 1; a <= m; ++a) {
        long long x = a, y = k;
        while (y) { long long t = x % y; x = y; y = t; }
        cls[a] = (int)(a / x);                          // x == gcd(a,k)
    }
    byClass.assign(m + 1, vector<int>());
    for (int a = 1; a <= m; ++a) byClass[cls[a]].push_back(a);   // ascending

    /* classes dividing s, stored in contiguous groups */
    classStart.assign(m + 2, 0);
    {
        vector<int> dcnt(m + 1, 0);
        for (int c = 1; c <= m; ++c)
            for (int s = c; s <= m; s += c) ++dcnt[s];
        classStart[1] = 0;
        for (int s = 1; s <= m; ++s) classStart[s + 1] = classStart[s] + dcnt[s];
        classDivs.assign(classStart[m + 1], 0);
        vector<int> pos(m + 1, 0);
        for (int s = 1; s <= m; ++s) pos[s] = classStart[s];
        for (int c = 1; c <= m; ++c)
            for (int s = c; s <= m; s += c) classDivs[pos[s]++] = c;
    }

    vector<int> spf(m + 1, 0), lpf(m + 1, 0);
    for (int i = 2; i <= m; ++i)
        if (!spf[i]) for (int j = i; j <= m; j += i) { if (!spf[j]) spf[j] = i; lpf[j] = i; }

    /* ---- four candidate parent rules, keep the cheapest ---- */
    vector<int> p0(m + 1, 0), p1(m + 1, 0), p2(m + 1, 0), p3(m + 1, 0);
    vector<long long> wv(m + 1, 0), wc(m + 1, 0);
    for (int c = 1; c <= m; ++c) {
        long long w = 0;
        for (size_t i = 0; i < byClass[c].size(); ++i) w += (long long)(m - byClass[c][i] + 1);
        wv[c] = w;
        wc[c] = (long long)byClass[c].size();
    }
    for (int s = 2; s <= m; ++s) {
        p0[s] = s / spf[s];                 // strip the smallest prime
        p1[s] = s / lpf[s];                 // strip the largest prime
        int tmp = s, bestQ = -1, bestQ2 = -1;
        long long bestLoss = -1, bestLoss2 = -1;
        while (tmp > 1) {
            int q = lpf[tmp], e = 0;
            while (tmp > 1 && tmp % q == 0) { tmp /= q; ++e; }
            long long loss = 0, loss2 = 0;
            for (int kk = classStart[s]; kk < classStart[s + 1]; ++kk) {
                int c = classDivs[kk];
                int t = c, ec = 0;
                while (t > 1 && t % q == 0) { t /= q; ++ec; }
                if (ec == e) { loss += wv[c]; loss2 += wc[c]; }
            }
            if (bestQ < 0 || loss < bestLoss) { bestLoss = loss; bestQ = q; }
            if (bestQ2 < 0 || loss2 < bestLoss2) { bestLoss2 = loss2; bestQ2 = q; }
        }
        p2[s] = (bestQ > 0) ? s / bestQ : s / spf[s];
        p3[s] = (bestQ2 > 0) ? s / bestQ2 : s / spf[s];
    }
    vector<vector<int> > cand;
    cand.push_back(p0); cand.push_back(p1); cand.push_back(p2); cand.push_back(p3);
    long long bestCost = -1;
    int bestIdx = 0;
    vector<int> bestSub;
    for (int i = 0; i < (int)cand.size(); ++i) {
        vector<int> sb;
        long long c = treeCost(cand[i], sb);
        if (bestCost < 0 || c < bestCost) { bestCost = c; bestIdx = i; bestSub = sb; }
    }
    par = cand[bestIdx];
    sub = bestSub;
    child.assign(m + 1, vector<int>());
    for (int s = 2; s <= m; ++s) child[par[s]].push_back(s);

    /* ---- values that first become usable at s ---- */
    delta.assign(m + 1, vector<int>());
    for (int s = 1; s <= m; ++s) {
        int pp = par[s];
        for (int kk = classStart[s]; kk < classStart[s + 1]; ++kk) {
            int c = classDivs[kk];
            if (pp && pp % c == 0) continue;
            const vector<int>& lst = byClass[c];
            for (size_t z = 0; z < lst.size(); ++z) delta[s].push_back(lst[z]);
        }
        if (delta[s].size() > 1) sort(delta[s].begin(), delta[s].end());
    }

    const int levels = 16;                  // tree depth <= log2(m) <= 11
    pool.assign((size_t)levels * (n + 1) * stride, 0);

    int* root = &pool[0];
    root[0] = 1;                            // dp[0][0] = 1
    const vector<int>& d1 = delta[1];
    for (size_t z = 0; z < d1.size(); ++z) {
        int a = d1[z];
        if (a > m) break;
        if (2 * a > m) pend.push_back(a);
        else addValue(root, a, m);
    }
    ans = 0;
    dfs(1, 1, root, m);
    printf("%d\n", ans);
    return 0;
}
