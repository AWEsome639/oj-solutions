#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;

int n;
ll k;

struct Matrix {
    int sz;
    vector<vector<ll> > a;
    Matrix() : sz(0) {}
    explicit Matrix(int s, bool ident = false) : sz(s), a(s, vector<ll>(s, 0)) {
        if (ident) {
            for (int i = 0; i < s; i++) a[i][i] = 1;
        }
    }
};

// Multiply two matrices modulo MOD.
Matrix multiply(const Matrix &x, const Matrix &y) {
    int s = x.sz;
    Matrix r(s);
    for (int i = 0; i < s; i++) {
        for (int t = 0; t < s; t++) {
            ll xv = x.a[i][t];
            if (xv == 0) continue;
            for (int j = 0; j < s; j++) {
                r.a[i][j] = (r.a[i][j] + xv * y.a[t][j]) % MOD;
            }
        }
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    Matrix base(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ll v;
            cin >> v;
            v %= MOD;
            if (v < 0) v += MOD;
            base.a[i][j] = v;
        }
    }

    // Binary exponentiation: result = A^k, starting from identity.
    Matrix res(n, true);
    Matrix cur = base;
    ll e = k;
    while (e > 0) {
        if (e & 1LL) res = multiply(res, cur);
        e >>= 1;
        if (e > 0) cur = multiply(cur, cur);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j) cout << ' ';
            cout << res.a[i][j];
        }
        cout << '\n';
    }
    return 0;
}
