#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A1, B1, C1, D1, A2, B2, C2, D2;
    while (cin >> A1 >> B1 >> C1 >> D1 >> A2 >> B2 >> C2 >> D2) {
        if (!A1 && !B1 && !C1 && !D1 && !A2 && !B2 && !C2 && !D2) break;
        bool found = false;
        i128 bestP = 0, bestQ = 1;
        auto consider = [&](i128 num, i128 den) {
            if (den < 0) { num = -num; den = -den; }
            if (num < 0) return;
            // check collision at t = num/den
            i128 R1 = (i128)A1 * num + (i128)B1 * den;
            i128 R2 = (i128)A2 * num + (i128)B2 * den;
            bool ok = false;
            if (R1 == 0 && R2 == 0) ok = true;
            if (!ok && R1 != 0 && R1 == R2) {
                i128 ang = (i128)(C1 - C2) * num + (i128)(D1 - D2) * den;
                i128 mod = (i128)360 * den;
                if (ang % mod == 0) ok = true;
            }
            if (!ok && R1 != 0 && R1 == -R2) {
                i128 ang = (i128)(C1 - C2) * num + (i128)(D1 - D2 - 180) * den;
                i128 mod = (i128)360 * den;
                if (ang % mod == 0) ok = true;
            }
            if (!ok) return;
            if (!found || num * bestQ < bestP * den) {
                found = true; bestP = num; bestQ = den;
            }
        };
        auto considerAngleAllT = [&](long long dC, long long dD) {
            if (dC == 0) {
                if (dD % 360 == 0) consider(0, 1);
            } else {
                long long r;
                if (dC > 0) r = ((-dD) % 360 + 360) % 360;
                else r = ((dD % 360) + 360) % 360;
                consider((i128)r, (i128)llabs(dC));
            }
        };
        consider(0, 1);
        // radius equal: (A1-A2)t + (B1-B2) = 0
        if (A1 != A2) {
            consider((i128)(B2 - B1), (i128)(A1 - A2));
        } else if (B1 == B2) {
            considerAngleAllT(C1 - C2, D1 - D2);
            if (A1 != 0) consider(-(i128)B1, (i128)A1);
        }
        // radius opposite: (A1+A2)t + (B1+B2) = 0
        long long sA = A1 + A2, sB = B1 + B2;
        if (sA != 0) {
            consider(-(i128)sB, (i128)sA);
        } else if (sB == 0) {
            considerAngleAllT(C1 - C2, D1 - D2 - 180);
            if (A1 != 0) consider(-(i128)B1, (i128)A1);
        }
        // origin candidates
        if (A1 == 0 && B1 == 0) {
            if (A2 != 0) consider(-(i128)B2, (i128)A2);
        } else if (A1 != 0) {
            consider(-(i128)B1, (i128)A1);
            if (A2 == 0 && B2 == 0) { /* already t0 or r1 zero candidate */ }
        }
        if (A2 == 0 && B2 == 0 && A1 != 0) {
            // handled by r1 zero candidate
        }
        if (found) {
            i128 p = bestP, q = bestQ;
            while (q != 0) { i128 r = p % q; p = q; q = r; }
            i128 g = p;
            if (g < 0) g = -g;
            long long outP = (long long)(bestP / g);
            long long outQ = (long long)(bestQ / g);
            cout << outP << ' ' << outQ << '\n';
        } else {
            cout << "0 0\n";
        }
    }
    return 0;
}
