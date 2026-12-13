#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int m;
struct Mat { int a[5][5]; };
struct Vec { int a[5]; };

Mat matMul(const Mat &A, const Mat &B) {
    Mat C;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) {
            long long s = 0;
            for (int k = 0; k < m; ++k) s += (long long)A.a[i][k] * B.a[k][j];
            C.a[i][j] = (int)(s % MOD);
        }
    return C;
}
Vec matVec(const Mat &A, const Vec &v) {
    Vec r;
    for (int i = 0; i < m; ++i) {
        long long s = 0;
        for (int k = 0; k < m; ++k) s += (long long)A.a[i][k] * v.a[k];
        r.a[i] = (int)(s % MOD);
    }
    return r;
}
Mat matPow(Mat A, int e) {
    Mat R;
    for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) R.a[i][j] = (i == j);
    while (e > 0) {
        if (e & 1) R = matMul(R, A);
        A = matMul(A, A);
        e >>= 1;
    }
    return R;
}

int main() {
    string s;
    cin >> s >> m;
    int n = (int)s.size();
    Mat M;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j)
            M.a[i][j] = (i == 0) ? 1 : (j == i - 1 ? 1 : 0);
    Mat I;
    for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) I.a[i][j] = (i == j);

    // B[L] = M^(10^L); Pow[L][d] = B[L]^d
    vector<Mat> B(n + 1);
    B[0] = M;
    for (int L = 1; L <= n; ++L) B[L] = matPow(B[L-1], 10);
    vector<vector<Mat> > Pow(n + 1, vector<Mat>(10));
    for (int L = 0; L <= n; ++L) {
        Pow[L][0] = I;
        for (int d = 1; d <= 9; ++d) Pow[L][d] = matMul(Pow[L][d-1], B[L]);
    }

    vector<Vec> S(n + 1);
    for (int i = 0; i < m; ++i) S[0].a[i] = (i == 0 ? 1 : 0);

    for (int i = 1; i <= n; ++i) {
        for (int k = 0; k < m; ++k) S[i].a[k] = 0;
        Mat A = I;
        for (int j = i - 1; j >= 0; --j) {
            int d = s[j] - '0';
            int L = i - j - 1;
            A = matMul(Pow[L][d], A);  // exponent d*10^L + v
            Vec add = matVec(A, S[j]);
            for (int k = 0; k < m; ++k) S[i].a[k] = (S[i].a[k] + add.a[k]) % MOD;
        }
    }
    printf("%d\n", S[n].a[0]);
    return 0;
}
// Time: O(n^2 * m^3 * log 10), Memory: O(n*m)
