#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXK = 500000;

    vector<long long> a(MAXK + 1);
    a[0] = 0;

    // Values already present in the sequence
    unordered_set<long long> used;
    used.reserve(1 << 21);
    used.max_load_factor(0.7f);
    used.insert(0);

    for (int m = 1; m <= MAXK; ++m) {
        long long cand = a[m - 1] - m;
        if (cand > 0 && used.find(cand) == used.end()) {
            a[m] = cand;
        } else {
            a[m] = a[m - 1] + m;
        }
        used.insert(a[m]);
    }

    long long k;
    while (cin >> k) {
        if (k == -1) break;
        cout << a[(int)k] << "\n";
    }
    return 0;
}
