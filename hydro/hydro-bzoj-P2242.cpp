#include <bits/stdc++.h>
using namespace std;

long long mod_pow(long long a, long long b, long long mod) {
    long long res = 1 % mod;
    while (b > 0) {
        if (b & 1) res = (__int128)res * a % mod;
        a = (__int128)a * a % mod;
        b >>= 1;
    }
    return res;
}

long long mod_inv(long long a, long long mod) {
    return mod_pow(a, mod - 2, mod);
}

long long bsgs(long long y, long long z, long long p) {
    if (y % p == 0) {
        if (z % p == 1) return 0;
        if (z % p == 0) return 1;
        return -1;
    }
    long long m = (long long)ceil(sqrt((double)p));
    unordered_map<long long, long long> table;
    long long cur = 1;
    for (long long j = 0; j < m; ++j) {
        if (table.find(cur) == table.end()) {
            table[cur] = j;
        }
        cur = (__int128)cur * y % p;
    }
    long long factor = mod_pow(y, p - 1 - m, p); // y^{-m} mod p
    cur = z % p;
    for (long long i = 0; i <= m; ++i) {
        auto it = table.find(cur);
        if (it != table.end()) {
            long long ans = i * m + it->second;
            if (ans < p) return ans;
        }
        cur = (__int128)cur * factor % p;
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, K;
    cin >> T >> K;
    while (T--) {
        long long y, z, p;
        cin >> y >> z >> p;
        if (K == 1) {
            cout << mod_pow(y, z, p) << "\n";
        } else if (K == 2) {
            if (y % p == 0) {
                if (z % p == 0) cout << 0 << "\n";
                else cout << "Orz, I cannot find x!\n";
            } else {
                long long x = (__int128)z * mod_inv(y, p) % p;
                cout << x << "\n";
            }
        } else { // K == 3
            long long ans = bsgs(y, z, p);
            if (ans == -1) cout << "Orz, I cannot find x!\n";
            else cout << ans << "\n";
        }
    }
    return 0;
}
