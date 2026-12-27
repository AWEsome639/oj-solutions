#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int K = 5;
const int MAXB = 64;

struct Mat {
    long long a[K][K];

    Mat() {
        memset(a, 0, sizeof(a));
    }
};

Mat multiply(const Mat& x, const Mat& y) {
    Mat r;
    for (int i = 0; i < K; ++i) {
        for (int k = 0; k < K; ++k) {
            if (x.a[i][k] == 0) continue;
            long long xik = x.a[i][k];
            for (int j = 0; j < K; ++j) {
                r.a[i][j] = (r.a[i][j] + xik * y.a[k][j]) % MOD;
            }
        }
    }
    return r;
}

array<long long, K> multiplyVec(const Mat& x, const array<long long, K>& v) {
    array<long long, K> r{};
    for (int i = 0; i < K; ++i) {
        long long sum = 0;
        for (int j = 0; j < K; ++j) {
            sum = (sum + x.a[i][j] * v[j]) % MOD;
        }
        r[i] = sum;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Mat A;
    A.a[0][0] = 1;
    A.a[0][1] = 2;
    A.a[0][2] = 0;
    A.a[0][3] = 5;
    A.a[0][4] = 1;

    A.a[1][0] = 1;
    A.a[2][1] = 1;
    A.a[3][2] = 1;
    A.a[4][3] = 1;

    vector<Mat> power(MAXB);
    power[0] = A;
    for (int i = 1; i < MAXB; ++i) {
        power[i] = multiply(power[i - 1], power[i - 1]);
    }

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        long long t[5];
        long long N;

        for (int i = 0; i < 5; ++i) cin >> t[i];
        cin >> N;

        if (N < 5) {
            cout << t[(int)N] % MOD << '\n';
            continue;
        }

        array<long long, K> state = {t[4], t[3], t[2], t[1], t[0]};
        long long exp = N - 4;
        int bit = 0;

        while (exp > 0) {
            if (exp & 1LL) {
                state = multiplyVec(power[bit], state);
            }
            exp >>= 1LL;
            ++bit;
        }

        cout << state[0] % MOD << '\n';
    }

    return 0;
}
