#include <bits/stdc++.h>
using namespace std;

struct Mat {
    long long a00, a01, a10, a11;
};

Mat mul(Mat A, Mat B, long long mod) {
    Mat C;
    C.a00 = (A.a00 * B.a00 + A.a01 * B.a10) % mod;
    C.a01 = (A.a00 * B.a01 + A.a01 * B.a11) % mod;
    C.a10 = (A.a10 * B.a00 + A.a11 * B.a10) % mod;
    C.a11 = (A.a10 * B.a01 + A.a11 * B.a11) % mod;
    return C;
}

Mat pow(Mat base, long long exp, long long mod) {
    Mat res = {1, 0, 0, 1};
    while (exp > 0) {
        if (exp & 1) res = mul(res, base, mod);
        base = mul(base, base, mod);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long n, m;
        cin >> n >> m;

        long long mod2 = 2 * m;
        Mat M = {6, mod2 - 1, 1, 0}; // 6, -1 mod mod2

        Mat P = pow(M, n - 1, mod2);
        long long x1 = 7, x0 = 1;
        long long xn = (P.a00 * x1 + P.a01 * x0) % mod2;
        long long a = ((xn - 1 + mod2) % mod2) / 2;

        long long modm = m;
        Mat M2 = {6, modm - 1, 1, 0};
        Mat P2 = pow(M2, n - 1, modm);
        long long y1 = 5, y0 = 1;
        long long yn = (P2.a00 * y1 + P2.a01 * y0) % modm;

        cout << a << " " << yn << "\n";
    }
    return 0;
}
