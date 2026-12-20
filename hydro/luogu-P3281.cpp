#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 20130427;

ll B;
vector<ll> pw, G, prefG, prefjG, totPref;
ll A, Bm1;

vector<ll> stripLead(vector<ll> v) {
    int i = 0;
    while (i < (int)v.size() && v[i] == 0) ++i;
    if (i == (int)v.size()) return vector<ll>{0};
    return vector<ll>(v.begin() + i, v.end());
}

void initAll(int maxLen) {
    Bm1 = (B - 1) % MOD;
    A = (B * (B - 1) / 2) % MOD;

    pw.assign(maxLen + 1, 1);
    G.assign(maxLen + 1, 1);
    prefG.assign(maxLen + 1, 0);
    prefjG.assign(maxLen + 1, 0);
    totPref.assign(maxLen + 1, 0);

    ll bm = B % MOD;
    for (int i = 1; i <= maxLen; ++i) {
        pw[i] = pw[i - 1] * bm % MOD;
    }

    // G[t] = 1 + B + ... + B^t
    G[0] = 1;
    for (int i = 1; i <= maxLen; ++i) {
        G[i] = (G[i - 1] * bm + 1) % MOD;
    }

    prefG[0] = G[0];
    prefjG[0] = 0;
    for (int i = 1; i <= maxLen; ++i) {
        prefG[i] = (prefG[i - 1] + G[i]) % MOD;
        prefjG[i] = (prefjG[i - 1] + (ll)i * G[i]) % MOD;
    }

    // totPref[m] = sum of substring sums over all numbers with length <= m
    for (int m = 1; m <= maxLen; ++m) {
        ll total;
        if (m == 1) {
            total = A;
        } else {
            ll sumW = ((ll)m * prefG[m - 2] % MOD - prefjG[m - 2] + MOD) % MOD;
            ll term1 = A * pw[m - 1] % MOD * G[m - 1] % MOD;
            ll term2 = A * Bm1 % MOD * pw[m - 2] % MOD * sumW % MOD;
            total = (term1 + term2) % MOD;
        }
        totPref[m] = (totPref[m - 1] + total) % MOD;
    }
}

ll prefixSum(vector<ll> N) {
    if (N.empty()) return 0;

    N = stripLead(N);
    int m = (int)N.size();

    ll ans = totPref[m - 1];
    ll cur = 0;

    for (int idx = 0; idx < m; ++idx) {
        int i = idx + 1;
        int t = m - i;
        ll wi = (ll)i * G[m - i] % MOD;

        ll lb = (i == 1 ? 1 : 0);
        ll upper = N[idx] - 1;
        ll c = (upper >= lb ? upper - lb + 1 : 0);

        if (c > 0) {
            ll sumD = c * lb + c * (c - 1) / 2;
            ll branchPrefix = ((c % MOD) * cur % MOD + (sumD % MOD) * wi % MOD) % MOD;
            ll add = pw[t] * branchPrefix % MOD;

            if (t >= 1) {
                int up = m - i - 1;
                ll suffixW = ((ll)m * prefG[up] % MOD - prefjG[up] % MOD + MOD) % MOD;
                ll suffixContribution = A * pw[t - 1] % MOD * suffixW % MOD;
                add = (add + (c % MOD) * suffixContribution) % MOD;
            }

            ans = (ans + add) % MOD;
        }

        cur = (cur + (N[idx] % MOD) * wi % MOD) % MOD;
    }

    ans = (ans + cur) % MOD;
    return ans;
}

vector<ll> decrementOne(vector<ll> v) {
    v = stripLead(v);

    if (v.size() == 1 && v[0] == 0) {
        return vector<ll>();
    }

    int i = (int)v.size() - 1;
    while (i >= 0 && v[i] == 0) {
        v[i] = B - 1;
        --i;
    }

    if (i >= 0) --v[i];

    return stripLead(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> B;

    int n;
    cin >> n;
    vector<ll> L(n);
    for (int i = 0; i < n; ++i) cin >> L[i];

    int m;
    cin >> m;
    vector<ll> R(m);
    for (int i = 0; i < m; ++i) cin >> R[i];

    initAll(max(n, m) + 2);

    ll sumR = prefixSum(R);
    vector<ll> LminusOne = decrementOne(L);
    ll sumLminusOne = prefixSum(LminusOne);

    ll ans = (sumR - sumLminusOne) % MOD;
    if (ans < 0) ans += MOD;

    cout << ans << '\n';
    return 0;
}
