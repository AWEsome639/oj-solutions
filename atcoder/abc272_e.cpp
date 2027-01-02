#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll flr(ll x, ll b){ if (x >= 0) return x / b; return -((-x + b - 1) / b); }
static ll cl(ll x, ll b){ return -flr(-x, b); }
int main(){
    int N, M; if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<ll> A(N);
    for (int i = 0; i < N; i++) scanf("%lld", &A[i]);
    vector<vector<int> > buck(M + 1);
    for (int i = 0; i < N; i++){
        ll step = i + 1;
        ll m0 = max(1LL, cl(-A[i], step));
        ll m1 = min((ll)M, flr((ll)N - A[i], step));
        for (ll m = m0; m <= m1; m++){
            ll v = A[i] + step * m;
            if (v >= 0 && v <= N) buck[m].push_back((int)v);
        }
    }
    vector<int> mark(N + 2, -1);
    vector<int> out(M + 1, 0);
    for (int m = 1; m <= M; m++){
        for (size_t t = 0; t < buck[m].size(); t++) mark[buck[m][t]] = m;
        int k = 0; while (k <= N && mark[k] == m) k++;
        out[m] = k;
        buck[m].clear();
    }
    for (int m = 1; m <= M; m++) printf("%d\n", out[m]);
    return 0;
}
