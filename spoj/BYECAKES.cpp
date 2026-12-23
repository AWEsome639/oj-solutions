#include <bits/stdc++.h>
using namespace std;

int main() {
    long long e, f, s, m, ep, fp, sp, mp;
    while (cin >> e >> f >> s >> m >> ep >> fp >> sp >> mp) {
        // termination line: all eight values are -1
        if (e == -1 && f == -1 && s == -1 && m == -1 &&
            ep == -1 && fp == -1 && sp == -1 && mp == -1) break;

        // smallest integer number of cakes covering every ingredient
        long long k = 0;
        k = max(k, (e + ep - 1) / ep);
        k = max(k, (f + fp - 1) / fp);
        k = max(k, (s + sp - 1) / sp);
        k = max(k, (m + mp - 1) / mp);

        cout << k * ep - e << ' ' << k * fp - f << ' '
             << k * sp - s << ' ' << k * mp - m << '\n';
    }
    return 0;
}
