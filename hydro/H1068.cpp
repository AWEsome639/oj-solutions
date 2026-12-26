#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 60);

static ll hungarian(const vector<vector<ll> >& a, int n) {
    vector<ll> u(n + 1, 0), v(n + 1, 0), minv(n + 1);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    vector<char> used(n + 1);
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        for (int j = 1; j <= n; j++) { minv[j] = INF; used[j] = 0; }
        do {
            used[j0] = 1;
            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;
            for (int j = 1; j <= n; j++) {
                if (!used[j]) {
                    ll cur = a[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            }
            for (int j = 0; j <= n; j++) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }
    return -v[0];
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<ll> > a(n + 1, vector<ll>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) scanf("%lld", &a[i][j]);
    ll mn = hungarian(a, n);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) a[i][j] = -a[i][j];
    ll mx = -hungarian(a, n);
    printf("%lld\n%lld\n", mn, mx);
    return 0;
}
