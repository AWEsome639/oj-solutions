#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// Function to calculate modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    vector<long long> results(t);

    for (int i = 0; i < t; ++i) {
        long long n;
        cin >> n;

        if (n == 1) {
            results[i] = 1;
        } else if (n == 2) {
            results[i] = 2;
        } else if (n == 3) {
            results[i] = 3;
        } else {
            long long parts_of_3 = n / 3;
            long long remainder = n % 3;

            if (remainder == 0) {
                results[i] = mod_exp(3, parts_of_3, MOD);
            } else if (remainder == 1) {
                results[i] = (mod_exp(3, parts_of_3 - 1, MOD) * 4) % MOD;
            } else { // remainder == 2
                results[i] = (mod_exp(3, parts_of_3, MOD) * 2) % MOD;
            }
        }
    }

    for (const auto &res : results) {
        cout << res << '\n';
    }

    return 0;
}
