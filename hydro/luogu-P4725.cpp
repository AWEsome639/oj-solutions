#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

long long power_mod(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        long long wlen = power_mod(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = power_mod(wlen, MOD - 2);

        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);

                int x = u + v;
                if (x >= MOD) x -= MOD;

                int y = u - v;
                if (y < 0) y += MOD;

                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        long long inv_n = power_mod(n, MOD - 2);
        for (int i = 0; i < n; ++i) {
            a[i] = (int)((long long)a[i] * inv_n % MOD);
        }
    }
}

vector<int> multiply_prefix(vector<int> a, vector<int> b, int limit) {
    if (a.empty() || b.empty() || limit <= 0) return vector<int>();

    int result_size = (int)a.size() + (int)b.size() - 1;
    if (result_size > limit) result_size = limit;

    int need = (int)a.size() + (int)b.size() - 1;
    int sz = 1;
    while (sz < need) sz <<= 1;

    a.resize(sz);
    b.resize(sz);

    ntt(a, false);
    ntt(b, false);

    for (int i = 0; i < sz; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }

    ntt(a, true);
    a.resize(result_size);
    return a;
}

vector<int> polynomial_inverse(const vector<int>& a, int n) {
    vector<int> result(1, (int)power_mod(a[0], MOD - 2));
    int cur = 1;

    while (cur < n) {
        int m = min(cur * 2, n);

        vector<int> f(a.begin(), a.begin() + min((int)a.size(), m));
        vector<int> product = multiply_prefix(f, result, m);

        vector<int> factor(m, 0);
        for (int i = 0; i < (int)product.size(); ++i) {
            factor[i] = (MOD - product[i]) % MOD;
        }

        factor[0] += 2;
        if (factor[0] >= MOD) factor[0] -= MOD;

        result = multiply_prefix(result, factor, m);
        cur = m;
    }

    result.resize(n);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> inv_a = polynomial_inverse(a, n - 1);

    vector<int> derivative(n - 1);
    for (int i = 1; i < n; ++i) {
        derivative[i - 1] = (int)((long long)i * a[i] % MOD);
    }

    vector<int> quotient = multiply_prefix(derivative, inv_a, n - 1);

    vector<int> inv_num(n);
    inv_num[1] = 1;
    for (int i = 2; i < n; ++i) {
        inv_num[i] = (int)((long long)(MOD - MOD / i) * inv_num[MOD % i] % MOD);
    }

    vector<int> answer(n, 0);
    for (int i = 1; i < n; ++i) {
        answer[i] = (int)((long long)quotient[i - 1] * inv_num[i] % MOD);
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';

    return 0;
}
