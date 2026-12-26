#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll A, B, C, D;
    if (!(cin >> A >> B >> C >> D)) return 0;

    // In unit cell (i,j), g(x,y)=floor(x)+floor(y/2)+floor((x+y)/2) has even parity
    // exactly on the black region. If i+j is odd, the diagonal line x+y=i+j+1
    // splits the cell into two equal triangles (one black, one white): twice-area 1.
    // If i+j is even, the whole cell is one color: twice-area 2 if floor(i/2) even
    // (i mod 4 in {0,1}), otherwise 0. The contribution pattern is 4-periodic in x
    // and 2-periodic in y, with total 8 per 4x2 tile.
    int v[4][2];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j) {
            if ((i + j) & 1)
                v[i][j] = 1;
            else
                v[i][j] = (i % 4 < 2) ? 2 : 0;
        }
    int colPref[4] = {};  // sum over j=0..1 for i<k
    int rowSum[2] = {};   // sum over i=0..3 for j<k
    int pref[4][2] = {};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j) {
            colPref[i] += v[i][j];
            rowSum[j] += v[i][j];
        }
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j) pref[i][j] = v[i][j];

    auto F = [&](ll x, ll y) -> ll {
        // Twice black area over [0,x) x [0,y) under periodic extension to all Z.
        ll rx = ((x % 4) + 4) % 4;
        ll ry = ((y % 2) + 2) % 2;
        ll qx = (x - rx) / 4;
        ll qy = (y - ry) / 2;
        ll colStrip = 0;
        for (int i = 0; i < rx; ++i) colStrip += colPref[i];
        ll rowStrip = 0;
        for (int j = 0; j < ry; ++j) rowStrip += rowSum[j];
        ll corner = 0;
        for (int i = 0; i < rx; ++i)
            for (int j = 0; j < ry; ++j) corner += pref[i][j];
        return qx * qy * 8 + qy * colStrip + qx * rowStrip + corner;
    };

    ll ans = F(C, D) - F(A, D) - F(C, B) + F(A, B);
    cout << ans << '\n';
    return 0;
}
