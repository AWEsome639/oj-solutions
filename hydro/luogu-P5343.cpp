#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;

vector<int> multiply_mod(const vector<int> &a, const vector<int> &b,
                         const vector<int> &c, int K) {
    vector<int> prod(2 * K - 1, 0);
    for (int i = 0; i < K; ++i) {
        if (a[i] == 0) continue;
        for (int j = 0; j < K; ++j) {
            prod[i + j] = (prod[i + j] + (ll)a[i] * b[j]) % MOD;
        }
    }
    for (int d = 2 * K - 2; d >= K; --d) {
        int val = prod[d];
        if (val == 0) continue;
        for (int j = 1; j <= K; ++j) {
            prod[d - j] = (prod[d - j] + (ll)val * c[j]) % MOD;
        }
    }
    prod.resize(K);
    return prod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    if (!(cin >> n)) return 0;

    bool in_pr[101] = {};
    bool in_nf[101] = {};

    int pr;
    cin >> pr;
    for (int i = 0; i < pr; ++i) {
        int x;
        cin >> x;
        if (x >= 1 && x <= 100) in_pr[x] = true;
    }

    int nf;
    cin >> nf;
    for (int i = 0; i < nf; ++i) {
        int x;
        cin >> x;
        if (x >= 1 && x <= 100) in_nf[x] = true;
    }

    bool allowed[101] = {};
    int K = 0;
    for (int i = 1; i <= 100; ++i) {
        if (in_pr[i] && in_nf[i]) {
            allowed[i] = true;
            K = max(K, i);
        }
    }

    if (n == 0) {
        cout << 1 << '\n';
        return 0;
    }
    if (K == 0) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> c(K + 1, 0);
    for (int i = 1; i <= K; ++i) {
        if (allowed[i]) c[i] = 1;
    }

    vector<int> f(K, 0);
    f[0] = 1;
    for (int i = 1; i < K; ++i) {
        ll sum = 0;
        for (int j = 1; j <= i; ++j) {
            if (allowed[j]) sum += f[i - j];
        }
        f[i] = (int)(sum % MOD);
    }

    if (n < (ll)K) {
        cout << f[(int)n] << '\n';
        return 0;
    }

    vector<int> res(K, 0), base(K, 0);
    res[0] = 1;
    if (K == 1) {
        base[0] = c[1];
    } else {
        base[1] = 1;
    }

    ll e = n;
    while (e > 0) {
        if (e & 1LL) res = multiply_mod(res, base, c, K);
        e >>= 1LL;
        if (e > 0) base = multiply_mod(base, base, c, K);
    }

    ll ans = 0;
    for (int i = 0; i < K; ++i) {
        ans = (ans + (ll)res[i] * f[i]) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
