#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC371 C: enumerate all permutations perm of H vertices corresponding to G's
// vertices 0..N-1. For fixed perm, G edge (i,j) corresponds to H edge
// (perm[i],perm[j]); if their existence differs we must toggle that H edge,
// paying A[perm[i]][perm[j]]. N<=8 so 8! * C(N,2) is tiny.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int> > G(N, vector<int>(N, 0)), H(N, vector<int>(N, 0));
    int MG;
    cin >> MG;
    for (int i = 0; i < MG; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        G[u][v] = G[v][u] = 1;
    }
    int MH;
    cin >> MH;
    for (int i = 0; i < MH; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        H[a][b] = H[b][a] = 1;
    }
    vector<vector<ll> > A(N, vector<ll>(N, 0));
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            cin >> A[i][j];
            A[j][i] = A[i][j];
        }
    }
    vector<int> perm(N);
    for (int i = 0; i < N; ++i) perm[i] = i;
    ll ans = LLONG_MAX;
    do {
        ll cost = 0;
        for (int i = 0; i < N; ++i) {
            for (int j = i + 1; j < N; ++j) {
                if (G[i][j] != H[perm[i]][perm[j]]) {
                    cost += A[perm[i]][perm[j]];
                }
            }
        }
        if (cost < ans) ans = cost;
    } while (next_permutation(perm.begin(), perm.end()));
    cout << ans << '\n';
    return 0;
}
