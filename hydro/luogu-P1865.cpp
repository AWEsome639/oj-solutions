#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    // Sieve of Eratosthenes up to m
    vector<char> composite(m + 1, 0);
    for (int i = 2; 1LL * i * i <= m; ++i) {
        if (!composite[i]) {
            for (long long j = 1LL * i * i; j <= m; j += i) {
                composite[(int)j] = 1;
            }
        }
    }

    // Prefix count of primes
    vector<int> pref(m + 1, 0);
    for (int i = 1; i <= m; ++i) {
        pref[i] = pref[i - 1];
        if (i >= 2 && !composite[i]) {
            ++pref[i];
        }
    }

    while (n--) {
        long long l, r;
        cin >> l >> r;

        if (l < 1 || r > m) {
            cout << "Crossing the line\n";
        } else {
            int L = (int)l;
            int R = (int)r;
            cout << pref[R] - pref[L - 1] << '\n';
        }
    }

    return 0;
}
