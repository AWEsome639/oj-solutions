#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int n = (int)s.size();
    int d = n & -n;

    // A finite stopping time exists only if the string is d-periodic.
    for (int i = d; i < n; ++i) {
        if (s[i] != s[i - d]) {
            cout << "Party!\n";
            return 0;
        }
    }

    // Encode N=0, R=1, G=2, B=3; the transition is bitwise XOR.
    vector<unsigned char> a0(d), a1(d);
    for (int i = 0; i < d; ++i) {
        int v;
        if (s[i] == 'N') v = 0;
        else if (s[i] == 'R') v = 1;
        else if (s[i] == 'G') v = 2;
        else v = 3;
        a0[i] = (unsigned char)(v & 1);
        a1[i] = (unsigned char)((v >> 1) & 1);
    }

    // Superset XOR transform: after this, a[mask] is the XOR over all
    // indices i such that (i & mask) == mask.
    for (int step = 1; step < d; step <<= 1) {
        int block = step << 1;
        for (int base = 0; base < d; base += block) {
            for (int j = 0; j < step; ++j) {
                a0[base + j] ^= a0[base + step + j];
                a1[base + j] ^= a1[base + step + j];
            }
        }
    }

    // Smallest non-vanishing Hasse derivative order equals the
    // multiplicity of (z + 1) in the block polynomial.
    int v = d;
    for (int j = 0; j < d; ++j) {
        if (a0[j] || a1[j]) {
            v = j;
            break;
        }
    }

    cout << d - v << '\n';
    return 0;
}
