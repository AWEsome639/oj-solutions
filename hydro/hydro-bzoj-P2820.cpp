#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<pair<int,int>> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; i++) {
        int N, M;
        cin >> N >> M;
        qs[i] = {N, M};
        maxN = max(maxN, max(N, M));
    }
    vector<int8_t> mu(maxN + 1, 0);
    vector<bool> comp(maxN + 1, false);
    vector<int> primes;
    if (maxN >= 1) mu[1] = 1;
    for (int i = 2; i <= maxN; i++) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            long long v = 1LL * i * p;
            if (v > maxN) break;
            comp[(int)v] = true;
            if (i % p == 0) { mu[(int)v] = 0; break; }
            mu[(int)v] = (int8_t)(-mu[i]);
        }
    }
    vector<int> g(maxN + 1, 0);
    for (int p : primes) {
        for (int k = p; k <= maxN; k += p) {
            g[k] += (int)mu[k / p];
        }
    }
    for (int i = 1; i <= maxN; i++) g[i] += g[i - 1];
    for (int i = 0; i < T; i++) {
        int N = qs[i].first, M = qs[i].second;
        int lim = min(N, M);
        ll ans = 0;
        for (int l = 1, r; l <= lim; l = r + 1) {
            int qn = N / l, qm = M / l;
            r = min(N / qn, M / qm);
            if (r > lim) r = lim;
            int sumG = g[r] - g[l - 1];
            ans += (ll)sumG * qn * qm;
        }
        cout << ans << "\n";
    }
    return 0;
}
