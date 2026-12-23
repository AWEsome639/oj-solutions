#include <bits/stdc++.h>
using namespace std;

// Linear basis over GF(2) for 60 bits
typedef unsigned long long ull;

int main() {
    int n, k;
    cin >> n >> k;
    vector<ull> basis(60, 0); // basis[i]: mask with highest bit at i

    for (int i = 0; i < n; ++i) {
        int c;
        cin >> c;
        ull mask = 0;
        for (int j = 0; j < c; ++j) {
            int a;
            cin >> a;
            // ability a (1-based), set bit (k-a)
            mask |= 1ULL << (k - a);
        }
        // Insert mask into basis
        ull x = mask;
        for (int b = k - 1; b >= 0; --b) {
            if ((x >> b) & 1) {
                if (!basis[b]) {
                    basis[b] = x;
                    break;
                }
                x ^= basis[b];
            }
        }
    }

    // Find maximal xor sum
    ull ans = 0;
    for (int b = k - 1; b >= 0; --b) {
        if ((ans ^ basis[b]) > ans) {
            ans ^= basis[b];
        }
    }
    cout << ans << endl;
    return 0;
}
