#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, caseNo = 0;
    while (cin >> n && n != 0) {
        caseNo++;
        long long D = 2LL * n;
        long long m = (long long)sqrtl((long double)D);
        while ((m + 1) * (m + 1) <= D) m++;
        while (m * m > D) m--;
        if (m * m == D) {
            cout << "Case " << caseNo << ": " << m << " " << 1 << '\n';
            continue;
        }
        long long a0 = m;
        long long mm = 0, dd = 1, a = a0;
        __int128 x0 = 0, x1 = 1, y0 = 1, y1 = 0;
        while (true) {
            __int128 x2 = (__int128)a * x1 + x0;
            __int128 y2 = (__int128)a * y1 + y0;
            __int128 val = x2 * x2 - (__int128)D * y2 * y2;
            if (val == 1) {
                cout << "Case " << caseNo << ": " << (long long)x2 << " " << (long long)y2 << '\n';
                break;
            }
            x0 = x1; x1 = x2;
            y0 = y1; y1 = y2;
            mm = dd * a - mm;
            dd = (D - mm * mm) / dd;
            a = (a0 + mm) / dd;
        }
    }
    return 0;
}
