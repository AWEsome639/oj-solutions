#include <bits/stdc++.h>
using namespace std;

// CZ_PROB3 - Ping Pong Probability

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long n;
        double p;
        cin >> n >> p;
        double ans = 0.5 + (p - 0.5) * pow(1 - 2 * p, n - 1);
        cout << ans << endl;
    }
    return 0;
}
