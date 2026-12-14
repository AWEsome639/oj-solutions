#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct Mat {
    long long v[3][3];
    Mat() {
        memset(v, 0, sizeof(v));
    }
};

Mat mul(const Mat &a, const Mat &b) {
    Mat c;
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 3; ++k) {
            if (a.v[i][k] == 0) continue;
            for (int j = 0; j < 3; ++j) {
                c.v[i][j] = (c.v[i][j] + a.v[i][k] * b.v[k][j]) % MOD;
            }
        }
    }
    return c;
}

Mat power(Mat base, long long exp) {
    Mat res;
    for (int i = 0; i < 3; ++i) res.v[i][i] = 1;

    while (exp > 0) {
        if (exp & 1LL) res = mul(res, base);
        base = mul(base, base);
        exp >>= 1LL;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long n;
        cin >> n;

        if (n <= 3) {
            cout << 1 << '\n';
            continue;
        }

        Mat base;
        base.v[0][0] = 1;
        base.v[0][2] = 1;
        base.v[1][0] = 1;
        base.v[2][1] = 1;

        Mat p = power(base, n - 3);

        long long ans = (p.v[0][0] + p.v[0][1] + p.v[0][2]) % MOD;
        cout << ans << '\n';
    }

    return 0;
}
