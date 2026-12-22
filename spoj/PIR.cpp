#include <bits/stdc++.h>
using namespace std;

using ld = long double;

ld det5(const vector<vector<ld>> &a) {
    ld res = 0;
    for (int i = 0; i < 5; ++i) {
        ld sign = (i%2 == 0 ? 1 : -1);
        vector<vector<ld>> m(4, vector<ld>(4));
        for (int j = 1; j < 5; ++j) {
            int col = 0;
            for (int k = 0; k < 5; ++k)
                if (k != i) m[j-1][col++] = a[j][k];
        }
        // compute 4x4 determinant
        ld d = 0;
        d += m[0][0]*(
            m[1][1]*m[2][2]*m[3][3]+m[1][2]*m[2][3]*m[3][1]+m[1][3]*m[2][1]*m[3][2]
            -m[1][3]*m[2][2]*m[3][1]-m[1][1]*m[2][3]*m[3][2]-m[1][2]*m[2][1]*m[3][3]);
        d -= m[0][1]*(
            m[1][0]*m[2][2]*m[3][3]+m[1][2]*m[2][3]*m[3][0]+m[1][3]*m[2][0]*m[3][2]
            -m[1][3]*m[2][2]*m[3][0]-m[1][0]*m[2][3]*m[3][2]-m[1][2]*m[2][0]*m[3][3]);
        d += m[0][2]*(
            m[1][0]*m[2][1]*m[3][3]+m[1][1]*m[2][3]*m[3][0]+m[1][3]*m[2][0]*m[3][1]
            -m[1][3]*m[2][1]*m[3][0]-m[1][0]*m[2][3]*m[3][1]-m[1][1]*m[2][0]*m[3][3]);
        d -= m[0][3]*(
            m[1][0]*m[2][1]*m[3][2]+m[1][1]*m[2][2]*m[3][0]+m[1][2]*m[2][0]*m[3][1]
            -m[1][2]*m[2][1]*m[3][0]-m[1][0]*m[2][2]*m[3][1]-m[1][1]*m[2][0]*m[3][2]);
        res += sign * a[0][i] * d;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    cout << fixed << setprecision(4);
    while (t--) {
        ld e[6];
        for (int i = 0; i < 6; ++i) cin >> e[i];
        vector<vector<ld>> m(5, vector<ld>(5));
        m[0][0] = 0;
        for (int i = 1; i < 5; ++i) m[0][i] = m[i][0] = 1;
        m[1][1] = 0;    m[1][2] = m[2][1] = e[0]*e[0];
        m[1][3] = m[3][1] = e[1]*e[1];
        m[1][4] = m[4][1] = e[2]*e[2];
        m[2][2] = 0;    m[2][3] = m[3][2] = e[3]*e[3];
        m[2][4] = m[4][2] = e[4]*e[4];
        m[3][3] = 0;    m[3][4] = m[4][3] = e[5]*e[5];
        m[4][4] = 0;
        ld d = det5(m);
        if (d <= 1e-8) d = 0; // handle precision + degenerate cases
        ld V = sqrtl(d/288.0);
        cout << V << '\n';
    }
}