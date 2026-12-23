#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, d;
    while (cin >> n >> d) {
        if (n == 0 && d == 0) break;

        // Josephus recurrence using 0-based positions.
        long long winner = 0;
        for (long long i = 2; i <= n; ++i) {
            winner = (winner + d) % i;
        }

        // Convert the 0-based position to the 1-based child number.
        cout << n << ' ' << d << ' ' << winner + 1 << '\n';
    }

    return 0;
}
