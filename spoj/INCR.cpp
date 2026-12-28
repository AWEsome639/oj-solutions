#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000000LL;

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // primes up to 40
    vector<int> primes;
    for (int x = 2; x <= 40; ++x) {
        bool ok = true;
        for (int d = 2; d * d <= x; ++d) if (x % d == 0) { ok = false; break; }
        if (ok) primes.push_back(x);
    }

    int T;
    cin >> T;
    while (T--) {
        int N, B;
        cin >> N >> B;
        if (B > N) {
            cout << 0 << "\n";
            continue;
        }
        // exponent of p in N!
        vector<int> factExp(primes.size(), 0);
        for (size_t pi = 0; pi < primes.size(); ++pi) {
            int p = primes[pi];
            int e = 0, q = N;
            while (q) { q /= p; e += q; }
            factExp[pi] = e;
        }

        long long ans = 0;

        function<void(int, int, vector<int>&)> gen = [&](int remaining, int max_part, vector<int>& lam) {
            if (remaining == 0) {
                int rows = (int)lam.size();
                // accumulate exponent of p in product of hook lengths
                vector<int> hookExp(primes.size(), 0);
                for (int i = 0; i < rows; ++i) {
                    for (int j = 0; j < lam[i]; ++j) {
                        int h = lam[i] - j;
                        for (int k = i + 1; k < rows; ++k) {
                            if (lam[k] > j) ++h;
                        }
                        for (size_t pi = 0; pi < primes.size(); ++pi) {
                            int p = primes[pi];
                            int x = h;
                            while (x % p == 0) { x /= p; ++hookExp[pi]; }
                        }
                    }
                }
                // f = prod p^(factExp - hookExp)
                long long f_mod = 1;
                for (size_t pi = 0; pi < primes.size(); ++pi) {
                    int e = factExp[pi] - hookExp[pi];
                    if (e > 0) f_mod = (f_mod * mod_pow(primes[pi], e)) % MOD;
                }
                ans = (ans + (f_mod * f_mod) % MOD) % MOD;
                return;
            }
            for (int x = min(max_part, remaining); x >= 1; --x) {
                lam.push_back(x);
                gen(remaining - x, x, lam);
                lam.pop_back();
            }
        };

        vector<int> lam;
        lam.push_back(B);
        gen(N - B, B, lam);
        cout << ans % MOD << "\n";
    }
    return 0;
}
