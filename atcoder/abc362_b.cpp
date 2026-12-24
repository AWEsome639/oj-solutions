#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long xa, ya, xb, yb, xc, yc;
    if (!(cin >> xa >> ya >> xb >> yb >> xc >> yc)) return 0;
    long long ab = (xa - xb) * (xa - xb) + (ya - yb) * (ya - yb);
    long long bc = (xb - xc) * (xb - xc) + (yb - yc) * (yb - yc);
    long long ca = (xc - xa) * (xc - xa) + (yc - ya) * (yc - ya);
    bool ok = (ab + bc == ca) || (bc + ca == ab) || (ca + ab == bc);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
