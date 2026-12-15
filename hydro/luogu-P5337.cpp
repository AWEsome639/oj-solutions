#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int K = 26;

struct Matrix {
    long long a[K][K];
    Matrix() {
        memset(a, 0, sizeof(a));
    }
};

Matrix multiply(const Matrix &x, const Matrix &y) {
    Matrix z;
    for (int i = 0; i < K; ++i) {
        for (int k = 0; k < K; ++k) {
            if (x.a[i][k] == 0) continue;
            long long xik = x.a[i][k];
            for (int j = 0; j < K; ++j) {
                if (y.a[k][j] == 0) continue;
                z.a[i][j] = (z.a[i][j] + xik * y.a[k][j]) % MOD;
            }
        }
    }
    return z;
}

array<long long, K> apply(const Matrix &m, const array<long long, K> &v) {
    array<long long, K> res;
    for (int i = 0; i < K; ++i) {
        long long sum = 0;
        for (int j = 0; j < K; ++j) {
            sum += m.a[i][j] * v[j] % MOD;
            if (sum >= MOD) sum -= MOD;
        }
        res[i] = sum;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    string s;
    cin >> s;

    Matrix base;

    for (int i = 0; i < K; ++i) {
        for (int j = 0; j < K; ++j) {
            base.a[i][j] = 1;
        }
    }

    for (size_t i = 0; i + 1 < s.size(); ++i) {
        int from = s[i] - 'a';
        int to = s[i + 1] - 'a';
        base.a[to][from] = 0;
    }

    array<long long, K> vec;
    vec.fill(1);

    long long e = n - 1;

    while (e > 0) {
        if (e & 1LL) {
            vec = apply(base, vec);
        }
        base = multiply(base, base);
        e >>= 1;
    }

    long long ans = 0;

    for (int i = 0; i < K; ++i) {
        ans += vec[i];
        if (ans >= MOD) ans -= MOD;
    }

    cout << ans << '\n';

    return 0;
}
