#include <bits/stdc++.h>
using namespace std;

/*
   CoaT: sum over all connected vertex subsets S of the k-th largest danger value of S.

   Idea: kth(S) = sum_{t=1..W} [ #nodes of S with d >= t  >=  k ].
   So answer = sum_t ( #connected subsets with at least k nodes whose d >= t ).
   For a fixed threshold t we run one rooted tree knapsack:
       f[u][j] = number of connected subsets inside subtree(u), containing u,
                 with j "big" nodes (d >= t); index K is a capped bucket ">= K".
   Every connected subset is counted exactly once, at its topmost node.
   Thresholds sharing the same big-set are identical, so only distinct values
   of d are processed, weighted by the size of the value gap.

   Complexity: O(D * n * K) worst case, D = number of distinct values,
   with D <= min(n, W) <= 1666 and all degrees capped by K.
*/

static const unsigned int MOD = 64123;
static const int MAXN = 1700;

int n, K, W;
int dval[MAXN];
vector<int> adj[MAXN];
int par2[MAXN], ord2[MAXN];

unsigned int poly[MAXN][MAXN];  /* poly[u][0..deg[u]] */
int degv[MAXN];
unsigned long long acc[MAXN];
int hasBig[MAXN];
unsigned int sc[MAXN];

int main() {
    if (scanf("%d %d %d", &n, &K, &W) != 3) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &dval[i]);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    /* BFS order rooted at 1, parents first */
    {
        int head = 0, tail = 0;
        ord2[tail++] = 1;
        par2[1] = 0;
        while (head < tail) {
            int u = ord2[head++];
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k];
                if (v == par2[u]) continue;
                par2[v] = u;
                ord2[tail++] = v;
            }
        }
    }
    /* distinct danger values, descending */
    static int vals[MAXN];
    for (int i = 1; i <= n; i++) vals[i - 1] = dval[i];
    sort(vals, vals + n);
    int m = (int)(unique(vals, vals + n) - vals);

    unsigned long long answer = 0;
    for (int vi = m - 1; vi >= 0; vi--) {
        int t = vals[vi];
        int nxt = (vi > 0) ? vals[vi - 1] : 0;
        int gap = t - nxt;

        int bigCnt = 0;
        for (int i = 1; i <= n; i++) if (dval[i] >= t) bigCnt++;
        if (bigCnt < K) continue;          /* cannot reach k big nodes */

        for (int oi = n - 1; oi >= 0; oi--) {
            int u = ord2[oi];
            unsigned int *fu = poly[u];
            int du;
            int hb;
            if (dval[u] >= t) { fu[0] = 0; fu[1] = 1; du = 1; hb = 1; }
            else { fu[0] = 1; fu[1] = 0; du = 0; hb = 0; }
            unsigned long long scal = 1;   /* product of (1 + ways) over all-big-free children */
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k];
                if (par2[v] != u) continue;     /* only real children */
                if (!hasBig[v]) {               /* child subtree has no big node: scalar factor */
                    scal = scal * (unsigned long long)(sc[v] + 1) % MOD;
                    continue;
                }
                hb = 1;
                unsigned int *fv = poly[v];
                int dv = degv[v];
                if (du == 0) {                  /* poly is the constant c: result is c * (1 + f[v]) */
                    unsigned long long c = fu[0];
                    if (!c) continue;
                    int nd = dv; if (nd > K) nd = K;
                    acc[0] = c + c * fv[0];
                    for (int i = 1; i <= nd; i++) acc[i] = c * fv[i];
                    for (int x = 0; x <= nd; x++) fu[x] = (unsigned int)(acc[x] % MOD);
                    du = nd;
                    continue;
                }
                if (du == 1 && fu[0] == 0) {    /* poly is c*x: result is c * x * (1 + f[v]) */
                    unsigned long long c = fu[1];
                    if (!c) continue;
                    int nd = dv + 1; if (nd > K) nd = K;
                    for (int x = 0; x <= nd; x++) acc[x] = 0;
                    acc[1] += c;
                    for (int i = 0; i <= dv; i++) {
                        int sh = i + 1; if (sh > K) sh = K;
                        acc[sh] += c * fv[i];
                    }
                    for (int x = 0; x <= nd; x++) fu[x] = (unsigned int)(acc[x] % MOD);
                    du = nd;
                    continue;
                }
                int nd = du + dv;
                if (nd > K) nd = K;
                for (int x = 0; x <= nd; x++) acc[x] = 0;
                for (int i = 0; i <= du; i++) {
                    unsigned long long gi = fu[i];
                    if (!gi) continue;
                    acc[i] += gi;                 /* the "do not take child" part */
                    for (int j = 0; j <= dv; j++) {
                        unsigned long long gj = fv[j];
                        if (!gj) continue;
                        int sh = i + j;
                        if (sh > K) sh = K;
                        acc[sh] += gi * gj;
                    }
                }
                for (int x = 0; x <= nd; x++) fu[x] = (unsigned int)(acc[x] % MOD);
                du = nd;
            }
            if (scal != 1) {
                for (int x = 0; x <= du; x++) fu[x] = (unsigned int)(fu[x] * scal % MOD);
            }
            degv[u] = du;
            hasBig[u] = hb;
            sc[u] = hb ? 0 : fu[0];
            if (du == K) answer += (unsigned long long)gap * fu[K];
        }
        answer %= MOD;
    }
    printf("%llu\n", answer % MOD);
    return 0;
}
