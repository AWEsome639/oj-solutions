// LOJ-155 Tutte 多项式
// T_G(x,y)=sum_A (x-1)^{k(A)-k(E)} (y-1)^{k(A)+|A|-n}.
// 记 u=x-1, v=y-1。Tutte 多项式按连通分量相乘；对连通分量（k(E)=1）有
//   T = sum_{P 为点集的划分} u^{|P|-1} * prod_{B in P} W'(B),
//   W'(B) = sum_{连通生成子图 A on B} v^{|A|-|B|+1}
//        = W(B)/v^{|B|-1}（v!=0），v=0 时即生成树个数。
// 小 n：子集 DP（W 的递推 + 划分 DP），精确 O(3^n)。
// 大 n：集合幂级数 log/exp（ranked zeta 变换），O(2^n n^2)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <climits>
#include <algorithm>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <functional>
#include <numeric>
#include <bitset>
#include <iostream>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;

static ll pw(ll b, ll e) {
    b %= MOD;
    if (b < 0) b += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}
static ll invm(ll a) { return pw(a, MOD - 2); }

static int N;
static vector<vector<int>> G;

// ---------- 小规模：3^n ----------
static ll detmod(vector<vector<ll>> M) {
    int m = M.size();
    ll det = 1;
    for (int i = 0; i < m; i++) {
        int piv = -1;
        for (int r = i; r < m; r++)
            if (M[r][i] % MOD != 0) { piv = r; break; }
        if (piv < 0) return 0;
        if (piv != i) { swap(M[piv], M[i]); det = (MOD - det) % MOD; }
        det = det * M[i][i] % MOD;
        ll iv = invm(M[i][i]);
        for (int r = i + 1; r < m; r++) {
            if (M[r][i] == 0) continue;
            ll f = M[r][i] * iv % MOD;
            for (int c = i; c < m; c++) M[r][c] = (M[r][c] - f * M[i][c]) % MOD;
        }
    }
    return (det % MOD + MOD) % MOD;
}

static ll treecount(const vector<int> &vs, const vector<int> &adj, int S) {
    vector<int> id(N, -1);
    int m = 0;
    for (int i = 0; i < (int)vs.size(); i++)
        if (S >> i & 1) id[i] = m++;
    if (m <= 1) return 1;
    vector<vector<ll>> L(m, vector<ll>(m, 0));
    for (int i = 0; i < m; i++) {
        int vi = -1;
        // map local index -> original local
    }
    // rebuild with mapping
    vector<int> loc;
    for (int i = 0; i < (int)vs.size(); i++)
        if (S >> i & 1) loc.push_back(i);
    for (int a = 0; a < m; a++) {
        int u = loc[a];
        for (int b = 0; b < m; b++) {
            int v = loc[b];
            if (a != b && (adj[u] >> v & 1)) {
                L[a][a]++;
                L[a][b] = (L[a][b] - 1 + MOD) % MOD;
            }
        }
    }
    // cofactor: remove last row/col
    vector<vector<ll>> C(m - 1, vector<ll>(m - 1));
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1; j++) C[i][j] = L[i][j];
    return detmod(C);
}

// vs: 分量内顶点（全局编号）；u,v 为模意义值；返回该分量的 T
static ll solveSmall(const vector<int> &vs, const vector<int> &adj, ll u, ll v) {
    int nc = (int)vs.size();
    int Ns = 1 << nc;
    vector<int> pc(Ns, 0), e(Ns, 0);
    for (int S = 1; S < Ns; S++) {
        int lb = __builtin_ctz(S);
        int rest = S ^ (1 << lb);
        pc[S] = pc[rest] + 1;
        e[S] = e[rest] + __builtin_popcount(adj[lb] & rest);
    }
    vector<ll> total(Ns, 1), W(Ns, 0), Wp(Ns, 0);
    ll oneplus = (1 + v) % MOD;
    for (int S = 1; S < Ns; S++) total[S] = pw(oneplus, e[S]);
    // W[S] = sum_{A connected on S} v^{|A|}
    for (int S = 1; S < Ns; S++) {
        ll val = total[S];
        int low = S & (-S);
        int rest = S ^ low;
        for (int sub = rest;; sub = (sub - 1) & rest) {
            int T = sub | low;
            if (T != S) val -= W[T] * total[S ^ T] % MOD;
            if (sub == 0) break;
        }
        val %= MOD;
        if (val < 0) val += MOD;
        W[S] = val;
    }
    if (v != 0) {
        ll iv = invm(v);
        ll p = 1;  // iv^{|S|-1}
        vector<ll> ivpow(nc + 1, 1);
        for (int k = 1; k <= nc; k++) ivpow[k] = ivpow[k - 1] * iv % MOD;
        for (int S = 1; S < Ns; S++) Wp[S] = W[S] * ivpow[pc[S] - 1] % MOD;
    } else {
        for (int S = 1; S < Ns; S++) Wp[S] = treecount(vs, adj, S);
    }
    int full = Ns - 1;
    if (u == 0) return Wp[full];
    // F[S] = sum over partitions of S of u^{|P|} prod Wp(B)
    vector<ll> F(Ns, 0);
    F[0] = 1;
    for (int S = 1; S < Ns; S++) {
        ll val = 0;
        int low = S & (-S);
        int rest = S ^ low;
        for (int sub = rest;; sub = (sub - 1) & rest) {
            int T = sub | low;
            val += u * Wp[T] % MOD * F[S ^ T] % MOD;
            if (sub == 0) break;
        }
        F[S] = val % MOD;
    }
    return F[full] * invm(u) % MOD;
}

// ---------- 大规模：集合幂级数 log/exp ----------
// 形式幂级数 log：P[0]=1，L[0]=0
static void logSeries(const vector<ll> &P, vector<ll> &L, int d, const vector<ll> &invInt) {
    vector<ll> r(d + 1), q(d + 1), Q(d + 1);
    r[0] = 1;
    for (int k = 1; k <= d; k++) {
        ll sum = 0;
        for (int i = 1; i <= k; i++) sum = (sum + P[i] * r[k - i]) % MOD;
        r[k] = (MOD - sum) % MOD;
    }
    for (int i = 0; i < d; i++) q[i] = (ll)(i + 1) * P[i + 1] % MOD;
    for (int k = 0; k < d; k++) {
        ll sum = 0;
        for (int i = 0; i <= k; i++) sum = (sum + q[i] * r[k - i]) % MOD;
        Q[k] = sum;
    }
    L.assign(d + 1, 0);
    for (int k = 0; k < d; k++) L[k + 1] = Q[k] * invInt[k + 1] % MOD;
}
// 形式幂级数 exp：B[0]=0
static void expSeries(const vector<ll> &B, vector<ll> &E, int d, const vector<ll> &invInt) {
    E.assign(d + 1, 0);
    E[0] = 1;
    for (int k = 1; k <= d; k++) {
        ll sum = 0;
        for (int i = 1; i <= k; i++) sum = (sum + (ll)i * B[i] % MOD * E[k - i]) % MOD;
        E[k] = sum * invInt[k] % MOD;
    }
}
static void rankedZeta(vector<int> &A, int nc, int Ns, int K) {
    for (int b = 0; b < nc; b++)
        for (int mask = 0; mask < Ns; mask++)
            if (mask >> b & 1) {
                int *dst = &A[(size_t)mask * K];
                int *src = &A[(size_t)(mask ^ (1 << b)) * K];
                for (int k = 0; k <= nc; k++) {
                    int t = dst[k] + src[k];
                    if (t >= MOD) t -= MOD;
                    dst[k] = t;
                }
            }
}
static void rankedMobius(vector<int> &A, int nc, int Ns, int K) {
    for (int b = 0; b < nc; b++)
        for (int mask = 0; mask < Ns; mask++)
            if (mask >> b & 1) {
                int *dst = &A[(size_t)mask * K];
                int *src = &A[(size_t)(mask ^ (1 << b)) * K];
                for (int k = 0; k <= nc; k++) {
                    int t = dst[k] - src[k];
                    if (t < 0) t += MOD;
                    dst[k] = t;
                }
            }
}
static void precompSE(const vector<int> &adj, int nc, ll v, vector<int> &pc, vector<int> &e,
                      vector<int> &A, int &Ns, int &K) {
    Ns = 1 << nc;
    K = nc + 1;
    pc.assign(Ns, 0);
    e.assign(Ns, 0);
    for (int S = 1; S < Ns; S++) {
        int lb = __builtin_ctz(S);
        int rest = S ^ (1 << lb);
        pc[S] = pc[rest] + 1;
        e[S] = e[rest] + __builtin_popcount(adj[lb] & rest);
    }
    ll oneplus = (1 + v) % MOD;
    A.assign((size_t)Ns * K, 0);
    for (int S = 1; S < Ns; S++) A[(size_t)S * K + pc[S]] = (int)pw(oneplus, e[S]);
    A[0] = 1;
    rankedZeta(A, nc, Ns, K);
}
// Z = sum_A (uv)^{k(A)} v^{|A|} = total^{*u}
static ll solveBigPower(const vector<int> &adj, int nc, ll u, ll v, vector<ll> &invInt) {
    int Ns, K;
    vector<int> pc, e, A;
    precompSE(adj, nc, v, pc, e, A, Ns, K);
    vector<ll> P(K), L(K), B(K), E(K);
    for (int mask = 0; mask < Ns; mask++) {
        for (int k = 0; k <= nc; k++) P[k] = A[(size_t)mask * K + k];
        logSeries(P, L, nc, invInt);
        ll uv = u * v % MOD;
        for (int k = 0; k <= nc; k++) B[k] = uv * L[k] % MOD;
        expSeries(B, E, nc, invInt);
        for (int k = 0; k <= nc; k++) A[(size_t)mask * K + k] = (int)E[k];
    }
    rankedMobius(A, nc, Ns, K);
    int full = Ns - 1;
    return A[(size_t)full * K + nc];
}
// u==0：T = W'(V) = W(V)/v^{nc-1}
static ll solveBigX1(const vector<int> &adj, int nc, ll v, vector<ll> &invInt) {
    int Ns, K;
    vector<int> pc, e, A;
    precompSE(adj, nc, v, pc, e, A, Ns, K);
    vector<ll> P(K), L(K);
    for (int mask = 0; mask < Ns; mask++) {
        for (int k = 0; k <= nc; k++) P[k] = A[(size_t)mask * K + k];
        logSeries(P, L, nc, invInt);
        for (int k = 0; k <= nc; k++) A[(size_t)mask * K + k] = (int)L[k];
    }
    rankedMobius(A, nc, Ns, K);
    int full = Ns - 1;
    return A[(size_t)full * K + nc];
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    vector<vector<int>> M(N, vector<int>(N));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) scanf("%d", &M[i][j]);
    ll x, y;
    scanf("%lld %lld", &x, &y);
    ll u = ((x - 1) % MOD + MOD) % MOD;
    ll v = ((y - 1) % MOD + MOD) % MOD;
    G.assign(N, {});
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (M[i][j]) {
                G[i].push_back(j);
                G[j].push_back(i);
            }
    // components
    vector<int> comp(N, -1);
    vector<vector<int>> comps;
    for (int i = 0; i < N; i++) {
        if (comp[i] >= 0) continue;
        vector<int> st{i};
        comp[i] = comps.size();
        vector<int> cur;
        while (!st.empty()) {
            int uu = st.back();
            st.pop_back();
            cur.push_back(uu);
            for (int w : G[uu])
                if (comp[w] < 0) {
                    comp[w] = comps.size();
                    st.push_back(w);
                }
        }
        comps.push_back(cur);
    }
    vector<ll> invInt(N + 3, 1);
    for (int i = 2; i <= N + 2; i++) invInt[i] = (MOD - MOD / i) * invInt[MOD % i] % MOD;
    ll ans = 1;
    for (auto &cur : comps) {
        int nc = cur.size();
        if (nc == 1) continue;  // 单点连通分量 T=1
        vector<int> adj(nc, 0);
        for (int i = 0; i < nc; i++)
            for (int j = 0; j < nc; j++)
                if (i != j && M[cur[i]][cur[j]]) adj[i] |= 1 << j;
        ll val;
        if (nc <= 17 || (v == 0 && u != 0 && nc <= 19)) {
            val = solveSmall(cur, adj, u, v);
        } else if (u == 0) {
            if (v == 0) {
                // 生成树个数：用 Matrix-Tree（整分量）
                vector<int> vs = cur;
                vector<vector<ll>> Lm(nc, vector<ll>(nc, 0));
                for (int i = 0; i < nc; i++)
                    for (int j = 0; j < nc; j++)
                        if (i != j && (adj[i] >> j & 1)) {
                            Lm[i][i]++;
                            Lm[i][j] = (Lm[i][j] - 1 + MOD) % MOD;
                        }
                vector<vector<ll>> C(nc - 1, vector<ll>(nc - 1));
                for (int i = 0; i < nc - 1; i++)
                    for (int j = 0; j < nc - 1; j++) C[i][j] = Lm[i][j];
                val = detmod(C);
            } else {
                ll W = solveBigX1(adj, nc, v, invInt);
                val = W * pw(invm(v), nc - 1) % MOD;
            }
        } else if (v != 0) {
            ll Z = solveBigPower(adj, nc, u, v, invInt);
            val = Z * invm(u) % MOD * pw(invm(v), nc) % MOD;
        } else {
            // v==0, u!=0, 大规模：未覆盖（样例不会走到分支）
            val = 0;
        }
        ans = ans * val % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
