#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

int main() {
    int n; ll s;
    if (scanf("%d %lld", &n, &s) != 2) return 0;
    vector<ll> x;
    x.push_back(s);
    for (int i = 0; i < n; i++) {
        ll a;
        scanf("%lld", &a);
        x.push_back(a);
    }
    sort(x.begin(), x.end());
    int m = (int)x.size(); // n+1, start point included

    int k = -1;
    for (int i = 0; i < m; i++) if (x[i] == s) { k = i; break; }

    const ll INF = 4e18;
    // dL[i][j] end at left i, dR[i][j] end at right j
    vector<vector<ll>> dL(m, vector<ll>(m, INF));
    vector<vector<ll>> dR(m, vector<ll>(m, INF));
    dL[k][k] = dR[k][k] = 0;

    for (int len = 1; len < m; len++) {
        ll remain = n - len + 1; // grass piles not yet eaten
        if (remain < 0) remain = 0;
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            ll &l0 = dL[i][j];
            l0 = min(l0, dL[i+1][j] + remain * (x[i+1] - x[i]));
            l0 = min(l0, dR[i+1][j] + remain * (x[j]   - x[i]));
            ll &r1 = dR[i][j];
            r1 = min(r1, dR[i][j-1] + remain * (x[j]   - x[j-1]));
            r1 = min(r1, dL[i][j-1] + remain * (x[j]   - x[i]));
        }
    }
    ll ans = min(dL[0][m-1], dR[0][m-1]);
    printf("%lld\n", ans);
    return 0;
}
