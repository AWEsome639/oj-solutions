#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000003;
const int MAXN = 1000000;

vector<int> spf;
vector<int> primes;

void sieve() {
    spf.assign(MAXN + 1, 0);
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > spf[i] || i * p > MAXN) break;
            spf[i * p] = p;
        }
    }
}

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int T;
    cin >> T;
    while (T--) {
        int N;
        long long k;
        cin >> N >> k;

        vector<int> pk(N + 1, 0);
        for (int p : primes) {
            if (p > N) break;
            pk[p] = (int)modpow(p, k);
        }

        vector<int> J(N + 1, 0);
        J[1] = 1;
        long long ans = 1;

        for (int i = 2; i <= N; ++i) {
            int p = spf[i];
            int m = i / p;
            long long val;
            if (m % p == 0) {
                val = (long long)J[m] * pk[p] % MOD;
            } else {
                val = (long long)J[m] * ((pk[p] - 1 + MOD) % MOD) % MOD;
            }
            J[i] = (int)val;
            ans = ans * J[i] % MOD;
        }

        cout << ans << "\n";
    }

    return 0;
}
