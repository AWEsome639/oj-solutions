#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    vector<int> queries(T);
    int maximum = 0;

    for (int i = 0; i < T; ++i) {
        cin >> queries[i];
        maximum = max(maximum, queries[i]);
    }

    /*
        Let E(n) be the expected number of iterations starting from n.
        E(n) = 1 + (E(0) + E(1) + ... + E(n - 1)) / n, with E(0) = 0.
        This simplifies to E(n) = 1 + 1 / 2 + ... + 1 / n.
    */
    vector<long double> expected(maximum + 1, 0.0L);

    for (int n = 1; n <= maximum; ++n) {
        expected[n] = expected[n - 1] + 1.0L / static_cast<long double>(n);
    }

    cout << fixed << setprecision(12);

    for (int i = 0; i < T; ++i) {
        cout << expected[queries[i]] << '\n';
    }

    return 0;
}
