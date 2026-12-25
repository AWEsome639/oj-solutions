#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 100;
struct Matrix { ll a[MAXN][MAXN]; };
int N;
ll CAP;
Matrix multiplyMinPlus(const Matrix &A, const Matrix &B) {
    Matrix C;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) C.a[i][j] = CAP;
    for (int i = 0; i < N; i++) {
        ll *crow = C.a[i];
        for (int k = 0; k < N; k++) {
            ll aik = A.a[i][k];
            if (aik >= CAP) continue;
            const ll *brow = B.a[k];
            for (int j = 0; j < N; j++) {
                ll b = brow[j];
                if (b >= CAP) continue;
                ll v = aik + b;
                if (v < crow[j]) crow[j] = v; // rows init to CAP, so values >= CAP are ignored
            }
        }
    }
    return C;
}
int main() {
    ll T;
    if (scanf("%d %lld", &N, &T) != 2) return 0;
    vector<int> K(N), Y(N);
    vector<vector<int>> G(N), H(N);
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &K[i], &Y[i]);
        G[i].resize(K[i]);
        H[i].resize(K[i]);
        for (int j = 0; j < K[i]; j++) scanf("%d", &G[i][j]);
        for (int j = 0; j < K[i]; j++) scanf("%d", &H[i][j]);
    }
    CAP = T + 1;
    Matrix M;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) M.a[i][j] = CAP;
    ll minW = CAP;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K[i]; j++) {
            int v = G[i][j] - 1;
            ll w = (ll)Y[i] + H[i][j]; // mature time + hatching time
            if (w < M.a[i][v]) M.a[i][v] = w;
            if (w < minW) minW = w;
        }
    }
    // Output = maximum number of edges (ancestors) in a walk of total time <= T.
    if (T < minW) { printf("0\n"); return 0; }
    ll maxEdges = T / minW;
    int hb = 63 - __builtin_clzll((unsigned long long)maxEdges);
    vector<Matrix> pw(hb + 1);
    pw[0] = M;
    for (int k = 1; k <= hb; k++) pw[k] = multiplyMinPlus(pw[k - 1], pw[k - 1]);
    vector<ll> vec(N, 0), cand(N);
    ll edges = 0;
    for (int k = hb; k >= 0; k--) {
        fill(cand.begin(), cand.end(), CAP);
        for (int i = 0; i < N; i++) {
            if (vec[i] >= CAP) continue;
            ll base = vec[i];
            for (int j = 0; j < N; j++) {
                ll p = pw[k].a[i][j];
                if (p >= CAP) continue;
                ll v = base + p;
                if (v < cand[j]) cand[j] = v; // v >= CAP cannot improve CAP
            }
        }
        ll mn = *min_element(cand.begin(), cand.end());
        if (mn <= T) {
            vec = cand;
            edges += (1LL << k);
        }
    }
    printf("%lld\n", edges);
    return 0;
}
