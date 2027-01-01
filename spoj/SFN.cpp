#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int D = 9;

struct Mat {
    long long a[D][D];
};

Mat mul(const Mat& A, const Mat& B) {
    Mat C;
    for (int i = 0; i < D; i++)
        for (int j = 0; j < D; j++)
            C.a[i][j] = 0;
    for (int k = 0; k < D; k++)
        for (int i = 0; i < D; i++) {
            if (A.a[i][k] == 0) continue;
            for (int j = 0; j < D; j++) {
                C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
            }
        }
    return C;
}

Mat matpow(Mat base, long long e) {
    Mat res;
    for (int i = 0; i < D; i++)
        for (int j = 0; j < D; j++)
            res.a[i][j] = (i == j) ? 1 : 0;
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    return res;
}

bool isSquare(int s) {
    return s == 1 || s == 4 || s == 9 || s == 16 || s == 25 || s == 36;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Mat T;
    for (int i = 0; i < D; i++)
        for (int j = 0; j < D; j++)
            T.a[i][j] = isSquare((i + 1) + (j + 1)) ? 0 : 1;

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        if (n == 1) {
            cout << 6 << '\n';
            continue;
        }
        Mat P = matpow(T, n - 1);
        long long ans = 0;
        for (int i = 0; i < D; i++)
            for (int j = 0; j < D; j++)
                ans = (ans + P.a[i][j]) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
