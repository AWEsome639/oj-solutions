#include <bits/stdc++.h>
using namespace std;

// Count occurrences of each digit in all numbers from 1 to n.
array<long long, 10> countUpTo(long long n) {
    array<long long, 10> res{};
    if (n <= 0) return res;

    for (long long factor = 1; factor <= n; factor *= 10) {
        long long higher = n / (factor * 10);
        long long cur = (n / factor) % 10;
        long long lower = n % factor;

        for (int d = 0; d <= 9; ++d) {
            if (d == 0) {
                if (higher > 0) {
                    res[d] += (higher - 1) * factor;
                    if (cur == 0) res[d] += lower + 1;
                    else res[d] += factor;
                }
            } else {
                res[d] += higher * factor;
                if (cur > d) res[d] += factor;
                else if (cur == d) res[d] += lower + 1;
            }
        }

        if (factor > n / 10) break;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;

    while (cin >> a >> b) {
        if (a == 0 && b == 0) break;

        if (a > b) swap(a, b);

        array<long long, 10> high = countUpTo(b);
        array<long long, 10> low = countUpTo(a - 1);

        for (int d = 0; d <= 9; ++d) {
            if (d > 0) cout << ' ';
            cout << high[d] - low[d];
        }
        cout << '\n';
    }

    return 0;
}
