#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10000000 + 5;

static int phi[MAXN];
static int primes[700000];
static long long pref[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    phi[1] = 1;
    int cnt = 0;

    for (int i = 2; i <= n; ++i) {
        if (phi[i] == 0) {
            phi[i] = i - 1;
            primes[cnt++] = i;
        }

        int limit = n / i;
        for (int j = 0; j < cnt; ++j) {
            int p = primes[j];
            if (p > limit) break;

            int v = i * p;
            if (i % p == 0) {
                phi[v] = phi[i] * p;
                break;
            } else {
                phi[v] = phi[i] * (p - 1);
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        pref[i] = pref[i - 1] + phi[i];
    }

    long long ans = 0;
    for (int j = 0; j < cnt; ++j) {
        ans += 2LL * pref[n / primes[j]] - 1LL;
    }

    cout << ans << '\n';
    return 0;
}
