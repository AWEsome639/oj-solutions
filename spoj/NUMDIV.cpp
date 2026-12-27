#include <bits/stdc++.h>
// NUMDIV - number of divisors of N (N up to 1e18)
// Miller-Rabin (bases: 2,3,5,7,11,13,17,19,23,29,31,37), Pollard Rho, __int128 mul

using namespace std;
using ull = unsigned long long;
using ll = long long;

// Fast modular multiplication for 64-bit numbers using __int128
ull mulmod(ull a, ull b, ull mod) {
    return ull((__int128)a * b % mod);
}

// Modular exponentiation
ull powmod(ull a, ull b, ull mod) {
    ull res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = mulmod(res, a, mod);
        a = mulmod(a, a, mod);
        b >>= 1;
    }
    return res;
}

// Miller-Rabin deterministic for 64-bit
bool is_prime(ull n) {
    if (n < 2) return false;
    if (n < 4) return true;
    if ((n & 1) == 0) return false;
    static const ull bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    for (ull a : bases) {
        if (a >= n) break;
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                ok = true;
                break;
            }
        }
        if (!ok) return false;
    }
    return true;
}

// Pollard's Rho
ull pollard_rho(ull n) {
    if (n % 2 == 0) return 2;
    static std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    ull c = rng() % (n - 1) + 1;
    ull x = rng() % (n - 1) + 1;
    ull y = x;
    ull d = 1;
    while (d == 1) {
        x = (mulmod(x, x, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        d = std::__gcd((ull)(x > y ? x - y : y - x), n);
        if (d == n) {
            c = rng() % (n - 1) + 1;
            x = rng() % (n - 1) + 1;
            y = x;
            d = 1;
        }
    }
    return d;
}

// Trial division for small factors
void trial_div(ull &n, std::map<ull, int> &facs) {
    for (ull p = 2; p*p <= n && p <= 1000000; ++p) {
        if (n % p == 0) {
            int cnt = 0;
            while (n % p == 0) {
                n /= p;
                ++cnt;
            }
            facs[p] += cnt;
        }
    }
}

// Factorization
void factor(ull n, std::map<ull, int> &facs) {
    if (n == 1) return;
    if (is_prime(n)) {
        facs[n]++;
        return;
    }
    trial_div(n, facs);
    if (n == 1) return;
    if (is_prime(n)) {
        facs[n]++;
        return;
    }
    ull d = pollard_rho(n);
    factor(d, facs);
    factor(n/d, facs);
}

int main() {
    int T;
    std::cin >> T;
    std::vector<ull> nums;
    ull x;
    while (nums.size() < (size_t)T && std::cin >> x) nums.push_back(x);
    for (ull n : nums) {
        if (n == 1) {
            std::cout << "1\n";
            continue;
        }
        std::map<ull, int> facs;
        factor(n, facs);
        ull ans = 1;
        for (auto &p : facs) {
            ans *= (p.second + 1);
        }
        std::cout << ans << "\n";
    }
    return 0;
}
