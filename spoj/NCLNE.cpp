#include <bits/stdc++.h>
using namespace std;

// ASCII only comments
// For each test case, simulate the process as described

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    const uint64_t CAP = (1ULL << 60); // population cap

    while (T--) {
        int n;
        cin >> n;
        vector<uint32_t> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        uint64_t pop = 1; // initial population
        bool ok = true;
        for (int t = 0; t < n; ++t) {
            if (a[t] > pop) {
                ok = false;
                break;
            }
            if (t == n - 1) {
                if (a[t] != pop) {
                    ok = false;
                }
            } else {
                pop = 2 * (pop - a[t]);
                if (pop > CAP) pop = CAP;
            }
        }
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}
