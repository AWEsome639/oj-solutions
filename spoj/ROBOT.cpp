#include <bits/stdc++.h>
using namespace std;

static inline long long modpow(long long base, long long exp, long long mod) {
    long long res = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int K;
        cin >> K;
        vector<pair<long long, long long>> factors;
        for (int i = 0; i < K; ++i) {
            long long p, a;
            cin >> p >> a;
            factors.emplace_back(p, a);
        }

        long long Mmod = 1;
        for (auto &pr : factors) {
            long long p = pr.first;
            long long a = pr.second;
            Mmod = (Mmod * modpow(p % 10000, a, 10000)) % 10000;
        }

        long long E = 1, O = 0;
        for (auto &pr : factors) {
            long long p = pr.first;
            if (p == 2) continue;
            long long w = (p - 1) % 10000;
            long long newE = (E + O * w) % 10000;
            long long newO = (O + E * w) % 10000;
            E = newE;
            O = newO;
        }

        long long businessman = (E - 1 + 10000) % 10000;
        long long hacker = O;
        long long doctors = ((Mmod - 1 - businessman - hacker) % 10000 + 10000) % 10000;

        cout << businessman << "\n";
        cout << hacker << "\n";
        cout << doctors << "\n";
    }

    return 0;
}
