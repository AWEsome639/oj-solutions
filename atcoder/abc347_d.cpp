#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b;
    unsigned long long C;
    if (!(cin >> a >> b >> C)) return 0;

    vector<int> ones, zeros;
    for (int i = 0; i < 60; ++i) {
        if ((C >> i) & 1ULL)
            ones.push_back(i);
        else
            zeros.push_back(i);
    }
    int n1 = (int)ones.size();
    int n0 = (int)zeros.size();
    bool found = false;
    for (int k = 0; k <= n1 && !found; ++k) {
        // k one-bits of C go to X, n1-k go to Y.
        // z zero-bits of C are set in both X and Y.
        int zx = a - k;
        int zy = b - (n1 - k);
        if (zx < 0 || zy < 0 || zx > n0 || zy > n0 || zx != zy) continue;
        int z = zx;
        unsigned long long X = 0, Y = 0;
        for (int i = 0; i < n1; ++i) {
            if (i < k)
                X |= (1ULL << ones[i]);
            else
                Y |= (1ULL << ones[i]);
        }
        for (int i = 0; i < z; ++i) {
            X |= (1ULL << zeros[i]);
            Y |= (1ULL << zeros[i]);
        }
        cout << X << ' ' << Y << '\n';
        found = true;
    }
    if (!found) cout << -1 << '\n';
    return 0;
}
