#include <bits/stdc++.h>
using namespace std;

int main() {
    // Fast input/output for up to 1e5 values.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    if (!(cin >> n)) {
        return 0;
    }

    long long total = 0;
    // There are exactly n - 1 travel times. When n == 1 the loop body
    // never runs and the answer stays 0.
    for (int i = 0; i < n - 1; ++i) {
        long long a = 0;
        if (cin >> a) {
            total += a;
        }
    }

    cout << total << "\n";
    return 0;
}
