#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    // total alcohol intake in hundredths of milliliters
    long long total = 0;
    for (int i = 1; i <= N; ++i) {
        int V, P;
        cin >> V >> P;
        // add V * P to total (hundredths of ml)
        total += 1LL * V * P;
        // compare with X * 100 (to avoid floating point)
        if (total > X * 100LL) {
            cout << i << endl;
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}
