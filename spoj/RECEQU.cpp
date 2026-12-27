#include <bits/stdc++.h>
// RECEQU - Recurrence Equation Finder
// Brute force a,b in [0,10], for each, use matrix fast power to compute f(i) mod k
// Check all given (i, xi) pairs

using namespace std;
typedef long long ll;

// 2x2 matrix multiplication mod k
void mat_mult(ll a[2][2], ll b[2][2], ll res[2][2], ll k) {
    ll tmp[2][2];
    tmp[0][0] = (a[0][0]*b[0][0] + a[0][1]*b[1][0]) % k;
    tmp[0][1] = (a[0][0]*b[0][1] + a[0][1]*b[1][1]) % k;
    tmp[1][0] = (a[1][0]*b[0][0] + a[1][1]*b[1][0]) % k;
    tmp[1][1] = (a[1][0]*b[0][1] + a[1][1]*b[1][1]) % k;
    res[0][0] = tmp[0][0];
    res[0][1] = tmp[0][1];
    res[1][0] = tmp[1][0];
    res[1][1] = tmp[1][1];
}

// 2x2 matrix exponentiation mod k
void mat_pow(ll M[2][2], ll n, ll res[2][2], ll k) {
    // Initialize res as identity
    res[0][0] = 1; res[0][1] = 0;
    res[1][0] = 0; res[1][1] = 1;
    ll base[2][2] = { {M[0][0], M[0][1]}, {M[1][0], M[1][1]} };
    while(n) {
        if(n&1) {
            ll tmp[2][2];
            mat_mult(res, base, tmp, k);
            res[0][0] = tmp[0][0];
            res[0][1] = tmp[0][1];
            res[1][0] = tmp[1][0];
            res[1][1] = tmp[1][1];
        }
        ll tmp[2][2];
        mat_mult(base, base, tmp, k);
        base[0][0] = tmp[0][0];
        base[0][1] = tmp[0][1];
        base[1][0] = tmp[1][0];
        base[1][1] = tmp[1][1];
        n >>= 1;
    }
}

// Compute f(n) mod k given a,b,f0,f1,k
ll get_f(ll n, ll a, ll b, ll f0, ll f1, ll k) {
    if(n == 0) return f0 % k;
    if(n == 1) return f1 % k;
    ll M[2][2] = { {a%k, b%k}, {1, 0} };
    ll res[2][2];
    mat_pow(M, n-1, res, k);
    // f(n) = res[0][0]*f1 + res[0][1]*f0
    ll fn = (res[0][0]*f1 + res[0][1]*f0) % k;
    return fn;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while(T--) {
        ll f0, f1, k;
        cin >> f0 >> f1 >> k;
        int m;
        cin >> m;
        vector<pair<ll,ll>> pairs(m);
        for(int i=0;i<m;++i) {
            ll idx, val;
            cin >> idx >> val;
            pairs[i] = {idx, val};
        }
        bool found = false;
        for(ll a=0;a<=10;++a) {
            for(ll b=0;b<=10;++b) {
                bool ok = true;
                for(int j=0;j<m;++j) {
                    ll idx = pairs[j].first;
                    ll val = pairs[j].second;
                    ll fn = get_f(idx, a, b, f0, f1, k);
                    if(fn != val) {
                        ok = false;
                        break;
                    }
                }
                if(ok) {
                    cout << a << " " << b << "\n";
                    found = true;
                    goto next_case;
                }
            }
        }
        next_case:;
    }
    return 0;
}
