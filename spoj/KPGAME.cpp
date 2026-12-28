#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(9);
    while (T--) {
        long long N;
        string ps, qs;
        cin >> N >> ps >> qs;
        ld P = stold(ps), Q = stold(qs);
        ld den = P + Q - P * Q;
        ld A = P / den;
        ld B = (1.0L - Q) * A;
        long long limit = min(N, 5000LL);
        for (long long n = 2; n <= limit; n++) {
            ld Ap = A, Bp = B;
            ld bestRes = 1e100L, bestA = A, bestB = B;
            for (int pi = 0; pi < 2; pi++) {
                ld pHi = (pi == 0) ? P : (1.0L - P);
                for (int qi = 0; qi < 2; qi++) {
                    ld qHi = (qi == 0) ? Q : (1.0L - Q);
                    ld d2 = pHi + qHi - pHi * qHi;
                    if (d2 < 1e-30L) continue;
                    ld Aval = (pHi * Bp + (1.0L - pHi) * qHi * Ap) / d2;
                    ld Bval = qHi * Ap + (1.0L - qHi) * Aval;
                    ld valA = pHi * Bp + (1.0L - pHi) * Bval;
                    ld valB = qHi * Ap + (1.0L - qHi) * Aval;
                    ld candA1 = P * Bp + (1.0L - P) * Bval;
                    ld candA2 = (1.0L - P) * Bp + P * Bval;
                    ld bestAval = max(candA1, candA2);
                    ld candB1 = Q * Ap + (1.0L - Q) * Aval;
                    ld candB2 = (1.0L - Q) * Ap + Q * Aval;
                    ld bestBval = min(candB1, candB2);
                    ld res = fabsl(valA - bestAval) + fabsl(valB - bestBval)
                           + fabsl(valA - Aval) + fabsl(valB - Bval);
                    if (res < bestRes) { bestRes = res; bestA = Aval; bestB = Bval; }
                }
            }
            A = bestA; B = bestB;
        }
        if (A < 0) A = 0;
        if (A > 1) A = 1;
        cout << (double)A << '\n';
    }
    return 0;
}
