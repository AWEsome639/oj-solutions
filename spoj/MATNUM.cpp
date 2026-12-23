#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Mat3 { int a[3][3]; };
static Mat3 mulMod(const Mat3 &A, const Mat3 &B, int mod) {
    Mat3 C;
    memset(C.a, 0, sizeof(C.a));
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k)
            if (A.a[i][k])
                for (int j = 0; j < 3; ++j)
                    C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % mod;
    return C;
}
static Mat3 POWERS[10][61];
int main() {
    for (int q = 2; q <= 9; ++q) {
        Mat3 base;
        memset(base.a, 0, sizeof(base.a));
        base.a[0][0] = 4 % q; base.a[0][1] = 1 % q;
        base.a[1][0] = 1 % q;
        base.a[2][0] = 4 % q; base.a[2][1] = 1 % q; base.a[2][2] = 10 % q;
        POWERS[q][0] = base;
        for (int b = 1; b <= 60; ++b) POWERS[q][b] = mulMod(POWERS[q][b - 1], POWERS[q][b - 1], q);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long P0, P1, N;
        int Q;
        scanf("%lld %lld %d %lld", &P0, &P1, &Q, &N);
        if (Q == 1) { out += "YES\n"; continue; }
        if (N == 1) { out += (P0 % Q == 0) ? "YES\n" : "NO\n"; continue; }
        int val1 = (int)((P0 * 10 + P1) % Q);
        if (N == 2) { out += (val1 == 0) ? "YES\n" : "NO\n"; continue; }
        ll exp = N - 2;
        int v[3] = {(int)(P1 % Q), (int)(P0 % Q), val1};
        for (int b = 0; b <= 60; ++b) {
            if ((exp >> b) & 1LL) {
                int nv[3] = {0, 0, 0};
                for (int i = 0; i < 3; ++i) {
                    long long s = 0;
                    for (int j = 0; j < 3; ++j) s += 1LL * POWERS[Q][b].a[i][j] * v[j];
                    nv[i] = (int)(s % Q);
                }
                for (int i = 0; i < 3; ++i) v[i] = nv[i];
            }
        }
        out += (v[2] == 0) ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
