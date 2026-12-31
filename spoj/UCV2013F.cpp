#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static int M;
static ll MODR;

/* multiply two polynomials of degree < M modulo the characteristic
   polynomial x^M = x^(M-1) + x^(M-2) + ... + 1  */
static vector<ll> polymul(const vector<ll>& a, const vector<ll>& b) {
    int n = M;
    vector<ll> c(2 * n - 1, 0);
    for (int i = 0; i < n; i++) {
        if (!a[i]) continue;
        for (int j = 0; j < n; j++) {
            if (!b[j]) continue;
            c[i + j] = (c[i + j] + a[i] % MODR * (b[j] % MODR)) % MODR;
        }
    }
    for (int k = 2 * n - 2; k >= n; k--) {
        ll v = c[k] % MODR;
        if (v) {
            for (int j = 1; j <= n; j++) {
                c[k - j] = (c[k - j] + v) % MODR;
            }
        }
    }
    c.resize(n);
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (true) {
        int m; ll Y; ll R;
        if (!(cin >> m >> Y >> R)) break;
        if (m == 0 && Y == 0 && R == 0) break;
        vector<ll> init(m);
        for (int i = 0; i < m; i++) cin >> init[i];
        M = m;
        MODR = R;
        if (MODR == 1) { cout << 0 << "\n"; continue; }

        /* S[n] = total population after n years (mod R) */
        vector<ll> cur(m);
        for (int i = 0; i < m; i++) cur[i] = init[i] % MODR;
        vector<ll> S;
        S.push_back(0);
        for (int i = 0; i < m; i++) S[0] = (S[0] + cur[i]) % MODR;
        ll ans;
        if (Y < (ll)m) {
            for (ll y = 1; y <= Y; y++) {
                vector<ll> nxt(m, 0);
                ll tot = 0;
                for (int i = 0; i < m; i++) tot = (tot + cur[i]) % MODR;
                nxt[0] = tot;
                for (int i = 1; i < m; i++) nxt[i] = cur[i - 1];
                cur.swap(nxt);
            }
            ll tot = 0;
            for (int i = 0; i < m; i++) tot = (tot + cur[i]) % MODR;
            cout << tot << "\n";
            continue;
        }
        /* need S[0..m-1] */
        for (ll y = 1; y <= (ll)m - 1; y++) {
            vector<ll> nxt(m, 0);
            ll tot = 0;
            for (int i = 0; i < m; i++) tot = (tot + cur[i]) % MODR;
            nxt[0] = tot;
            for (int i = 1; i < m; i++) nxt[i] = cur[i - 1];
            cur.swap(nxt);
            ll s = 0;
            for (int i = 0; i < m; i++) s = (s + cur[i]) % MODR;
            S.push_back(s);
        }
        /* x^Y mod char poly */
        vector<ll> res(m, 0), base(m, 0);
        res[0] = 1 % MODR;
        if (m == 1) { base[0] = 1 % MODR; }
        else { base[1] = 1 % MODR; }
        ll e = Y;
        while (e > 0) {
            if (e & 1LL) res = polymul(res, base);
            e >>= 1;
            if (e > 0) base = polymul(base, base);
        }
        ans = 0;
        for (int i = 0; i < m; i++) {
            ans = (ans + res[i] % MODR * (S[i] % MODR)) % MODR;
        }
        cout << ans << "\n";
    }
    return 0;
}
