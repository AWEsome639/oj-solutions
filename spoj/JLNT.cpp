#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N; ll L;
        scanf("%d %lld", &N, &L);
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        int maxc = N / 2;
        vector<vector<ll>> f(N + 1, vector<ll>(maxc + 1, INF));
        f[0][0] = 0;
        if (N >= 1) f[1][0] = 0;
        for (int i = 2; i <= N; ++i) {
            for (int c = 0; c <= maxc; ++c) {
                f[i][c] = f[i - 1][c];
                if (c >= 1 && f[i - 2][c - 1] < INF) {
                    ll cand = f[i - 2][c - 1] + (a[i - 1] - a[i - 2]);
                    if (cand < f[i][c]) f[i][c] = cand;
                }
            }
        }
        int best = 0;
        for (int c = 0; c <= maxc; ++c) if (f[N][c] <= L) best = c;
        out += "Case " + to_string(tc) + ": " + to_string(2 * best) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
