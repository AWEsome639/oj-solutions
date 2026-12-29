#include <bits/stdc++.h>
using namespace std;
unsigned int nimMul(unsigned int a, unsigned int b) {
    if (a < 2 || b < 2) return a * b;
    unsigned int mx = max(a, b);
    // largest Fermat 2-power F = 2^(2^k) <= mx
    unsigned int F = 2;
    while (F <= mx / F) F = F * F; // sequence: 2,4,16,256,65536...
    // if F*mx? ensure F <= mx and a,b < F*F
    // Note loop: F=F*F gives 4 from2, 16 from4, 256 from16, 65536 from256; condition F <= mx/F stops before exceeding mx
    unsigned int a1 = a / F, a0 = a % F;
    unsigned int b1 = b / F, b0 = b % F;
    unsigned int x1 = nimMul(a1, b1);
    unsigned int x2 = nimMul(a1, b0) ^ nimMul(a0, b1);
    unsigned int x3 = nimMul(a0, b0);
    return ((x1 ^ x2) * F) ^ nimMul(x1, F / 2) ^ x3;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        unsigned int xr = 0;
        for (int i = 0; i < m; i++) {
            int x, y;
            cin >> x >> y;
            xr ^= nimMul((unsigned)x, (unsigned)y);
        }
        cout << (xr ? 1 : 0) << "\n";
    }
    return 0;
}
