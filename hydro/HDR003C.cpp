#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> x(n + 1), y(n + 1), z(n + 1);
        for (int i = 1; i <= n; i++) scanf("%lld %lld %lld", &x[i], &y[i], &z[i]);
        vector<ll> A(n + 1, 0), B(n + 1, 0);
        // S_0 = 0 => A0 = B0 = 0
        for (int i = 1; i < n; i++) {
            ll invx = modpow(x[i], MOD - 2);
            ll yi = y[i] % MOD;
            // A_i = invx * yi * (A_{i-1} - 1)
            ll diff = A[i - 1] - 1; if (diff < 0) diff += MOD;
            A[i] = invx * yi % MOD * diff % MOD;
            // B_i = invx * (yi * B_{i-1} + z_i)
            B[i] = invx * ((yi * B[i - 1] + z[i]) % MOD) % MOD;
        }
        ll C = (x[n] + y[n]) % MOD;
        C = (C - y[n] % MOD * A[n - 1]) % MOD;
        if (C < 0) C += MOD;
        ll D = ((y[n] % MOD) * B[n - 1] + z[n]) % MOD;
        if (C == 0) {
            if (D != 0) out += "0\n";
            else out += "1000000007\n";
        } else {
            ll t = D * modpow(C, MOD - 2) % MOD;
            out += "1\n";
            vector<ll> S(n + 1);
            S[0] = 0;
            for (int i = 1; i < n; i++) S[i] = (A[i] * t + B[i]) % MOD;
            S[n] = t;
            for (int i = 1; i <= n; i++) {
                ll ai = S[i] - S[i - 1];
                if (ai < 0) ai += MOD;
                out += to_string(ai);
                if (i < n) out.push_back(' ');
            }
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
