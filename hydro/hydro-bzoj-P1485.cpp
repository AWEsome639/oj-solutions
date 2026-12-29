#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long P;
    cin >> n >> P;

    if (P == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int limit = 2 * n;
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= limit; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = false;
            }
        }
    }

    long long ans = 1;
    for (int p = 2; p <= limit; ++p) {
        if (!is_prime[p]) continue;

        long long e = 0;
        long long power = p;
        while (power <= limit) {
            e += limit / power;
            power *= p;
        }
        power = p;
        while (power <= n) {
            e -= n / power;
            power *= p;
        }
        power = p;
        while (power <= n + 1) {
            e -= (n + 1) / power;
            power *= p;
        }

        long long base = p % P;
        long long exp = e;
        long long res = 1;
        while (exp > 0) {
            if (exp & 1) {
                res = (res * base) % P;
            }
            base = (base * base) % P;
            exp >>= 1;
        }
        ans = (ans * res) % P;
    }

    cout << ans << '\n';
    return 0;
}
