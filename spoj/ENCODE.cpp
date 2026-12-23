#include <bits/stdc++.h>
using namespace std;
struct Mat { long long a[4][4]; };
static int P;
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    memset(&C, 0, sizeof(C));
    for (int i = 0; i < 4; ++i)
        for (int k = 0; k < 4; ++k) if (A.a[i][k])
            for (int j = 0; j < 4; ++j)
                C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % P;
    return C;
}
static long long modpow(long long a, long long e) {
    long long r = 1;
    a %= P;
    while (e > 0) { if (e & 1) r = r * a % P; a = a * a % P; e >>= 1; }
    return r;
}
// returns row 0 of T^(N-1) plus coefficients for F(N) = beta + alpha*h
static void coeffs(long long A, long long B, long long C, long long K, long long N, long long &alpha, long long &beta) {
    Mat T;
    memset(&T, 0, sizeof(T));
    T.a[0][1] = 1; T.a[0][2] = 1;
    T.a[1][0] = K % P; T.a[1][3] = 1;
    T.a[2][0] = 1; T.a[2][1] = K % P;
    T.a[3][2] = 1;
    Mat R;
    memset(&R, 0, sizeof(R));
    for (int i = 0; i < 4; ++i) R.a[i][i] = 1;
    long long e = N - 1;
    while (e > 0) {
        if (e & 1) R = mul(R, T);
        e >>= 1;
        if (e) T = mul(T, T);
    }
    alpha = R.a[0][3] % P;
    beta = (R.a[0][0] * (A % P) + R.a[0][1] * (B % P) + R.a[0][2] * (C % P)) % P;
}
int main() {
    string out;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &P) != 1) break;
        long long Ax, Bx, Cx, Kx, Nx;
        long long Ay, By, Cy, Ky, Ny;
        long long x;
        if (scanf("%lld %lld %lld %lld %lld", &Ax, &Bx, &Cx, &Kx, &Nx) != 5) break;
        scanf("%lld %lld %lld %lld %lld", &Ay, &By, &Cy, &Ky, &Ny);
        scanf("%lld", &x);
        long long alx, bex, aly, bey;
        coeffs(Ax, Bx, Cx, Kx, Nx, alx, bex);
        coeffs(Ay, By, Cy, Ky, Ny, aly, bey);
        long long rhs = (x - bex) % P; if (rhs < 0) rhs += P;
        if (alx % P == 0) {
            if (rhs != 0) { out += "UNKNOWN\n"; continue; }
            // any h is valid; y unique iff aly == 0
            if (aly % P == 0) { out += to_string(bey % P) + "\n"; }
            else out += "UNKNOWN\n";
        } else {
            long long inv = modpow(alx % P, P - 2);
            long long h0 = rhs * inv % P;
            long long y = (aly % P * h0 + bey) % P;
            out += to_string(y) + "\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
