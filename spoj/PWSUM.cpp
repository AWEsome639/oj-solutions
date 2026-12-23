#include <bits/stdc++.h>
using namespace std;

static const int MOD = 10007;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long mod_inv(long long a) {
    return mod_pow(a, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    if (!(cin >> k)) return 0;

    int d = k + 1;

    // P(i) = sum_{t=1}^{i} t^k mod MOD
    vector<int> val(d + 1, 0);
    for (int i = 1; i <= d; ++i) {
        int term = (int)mod_pow(i, k);
        val[i] = (val[i - 1] + term) % MOD;
    }

    // Forward differences: delta[j] = Delta^j P(0)
    vector<int> delta(d + 1, 0);
    vector<int> cur = val;
    for (int j = 0; j <= d; ++j) {
        delta[j] = cur[0];
        for (int i = 0; i < d - j; ++i) {
            cur[i] = cur[i + 1] - cur[i];
            if (cur[i] < 0) cur[i] += MOD;
        }
    }

    // P(x) = sum delta[j] * C(x, j)
    // Expand C(x, j) into powers of x.
    vector<int> res(d + 1, 0);
    vector<int> poly(d + 1, 0);
    poly[0] = 1;  // C(x, 0)

    for (int j = 0; j <= d; ++j) {
        long long c = delta[j];
        if (c != 0) {
            for (int i = 0; i <= j; ++i) {
                res[i] = (res[i] + c * poly[i]) % MOD;
            }
        }

        if (j == d) break;

        // C(x, j + 1) = C(x, j) * (x - j) / (j + 1)
        vector<int> nxt(d + 1, 0);
        for (int i = 0; i <= j; ++i) {
            nxt[i + 1] = (nxt[i + 1] + poly[i]) % MOD;
            nxt[i] = (nxt[i] - (long long)j * poly[i] % MOD + MOD) % MOD;
        }

        int inv = (int)mod_inv(j + 1);
        for (int i = 0; i <= j + 1; ++i) {
            nxt[i] = (long long)nxt[i] * inv % MOD;
        }
        poly = nxt;
    }

    for (int i = d; i >= 0; --i) {
        if (i != d) cout << " + ";
        cout << res[i] << "x^" << i;
    }
    cout << '\n';

    return 0;
}
