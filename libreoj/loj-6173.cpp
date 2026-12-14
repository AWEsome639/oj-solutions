#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll M1 = 1000000007LL;
const ll M2 = 1000000009LL;
const ll P = 91138233LL;
const ll Q = 97266353LL;

ll modpow(ll a, ll e, ll mod) {
    ll r = 1; a %= mod;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod; e >>= 1;
    }
    return r;
}

int n, m;
vector<string> a;
ll pwP1[115], pwQ1[115], ipwP1[115], ipwQ1[115];
ll pwP2[115], pwQ2[115], ipwP2[115], ipwQ2[115];
ll H1[115][115], H2[115][115];

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> m;
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) { string s; cin >> s; a[i] = " " + s; }
    for (int i = 0; i <= max(n, m); i++) {
        pwP1[i] = modpow(P, i, M1); pwQ1[i] = modpow(Q, i, M1);
        pwP2[i] = modpow(P, i, M2); pwQ2[i] = modpow(Q, i, M2);
        ipwP1[i] = modpow(pwP1[i], M1 - 2, M1); ipwQ1[i] = modpow(pwQ1[i], M1 - 2, M1);
        ipwP2[i] = modpow(pwP2[i], M2 - 2, M2); ipwQ2[i] = modpow(pwQ2[i], M2 - 2, M2);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            ll v = a[i][j] - 'A' + 1;
            ll c1 = v * pwP1[i] % M1 * pwQ1[j] % M1;
            ll c2 = v * pwP2[i] % M2 * pwQ2[j] % M2;
            H1[i][j] = (c1 + H1[i - 1][j] + H1[i][j - 1] - H1[i - 1][j - 1] % M1 + M1) % M1;
            H2[i][j] = (c2 + H2[i - 1][j] + H2[i][j - 1] - H2[i - 1][j - 1] % M2 + M2) % M2;
        }
    }
    set<pair<ll, ll>> seen;
    for (int r1 = 1; r1 <= n; r1++)
        for (int r2 = r1; r2 <= n; r2++)
            for (int c1 = 1; c1 <= m; c1++)
                for (int c2 = c1; c2 <= m; c2++) {
                    ll x1 = (H1[r2][c2] - H1[r1 - 1][c2] - H1[r2][c1 - 1] + H1[r1 - 1][c1 - 1]) % M1;
                    x1 = (x1 % M1 + M1) % M1;
                    x1 = x1 * ipwP1[r1 - 1] % M1 * ipwQ1[c1 - 1] % M1;
                    ll x2 = (H2[r2][c2] - H2[r1 - 1][c2] - H2[r2][c1 - 1] + H2[r1 - 1][c1 - 1]) % M2;
                    x2 = (x2 % M2 + M2) % M2;
                    x2 = x2 * ipwP2[r1 - 1] % M2 * ipwQ2[c1 - 1] % M2;
                    seen.insert({x1, x2});
                }
    cout << seen.size() << "\n";
    return 0;
}
// Time: O(n^2 m^2 log(nm)), Memory: O(n^2 m^2)
