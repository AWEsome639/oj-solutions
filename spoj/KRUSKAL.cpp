#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mod_mul(u64 a, u64 b, u64 mod) {
    return (u64)((u128)a * b % mod);
}

u64 mod_pow(u64 a, u64 d, u64 mod) {
    u64 res = 1;
    while (d) {
        if (d & 1) res = mod_mul(res, a, mod);
        a = mod_mul(a, a, mod);
        d >>= 1;
    }
    return res;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (u64 a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL}) {
        if (a >= n) continue;
        u64 x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) {
                comp = false;
                break;
            }
        }
        if (comp) return false;
    }
    return true;
}

u64 prev_prime(u64 h) {
    for (u64 x = h - 1; ; --x) {
        if (is_prime(x)) return x;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;
        u64 xr = 0;
        bool hot = false;
        int primeHeaps = 0;
        for (int i = 0; i < N; i++) {
            u64 h;
            cin >> h;
            bool hp = is_prime(h);
            if (hp) primeHeaps++;
            u64 p = prev_prime(h);
            if (h - p <= (u64)K) {
                hot = true;
            } else {
                u64 B = p + (u64)K + 1;
                u64 d = h - B;
                xr ^= (d % (u64)(K + 1));
            }
        }
        if (hot || (primeHeaps > 0 && N >= 2)) {
            cout << "YES\n";
        } else {
            cout << (xr != 0 ? "YES\n" : "NO\n");
        }
    }
    return 0;
}
