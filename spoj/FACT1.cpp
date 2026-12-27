#include <bits/stdc++.h>
// FACT1 - Integer Factorization (20 digits)
// C++14, no boost, no GCC builtins, safe mulmod for u128

using namespace std;

// Type alias for unsigned __int128
using u128 = unsigned __int128;
using u64 = uint64_t;
using i64 = int64_t;

// Convert decimal string to u128
u128 str_to_u128(const string& s) {
    u128 res = 0;
    for (char c : s) {
        res = res * 10 + (c - '0');
    }
    return res;
}

// Convert u128 to decimal string
string u128_to_str(u128 n) {
    if (n == 0) return "0";
    string s;
    while (n) {
        s += '0' + (n % 10);
        n /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

// Safe (a * b) % mod for u128, using binary method
u128 mulmod(u128 a, u128 b, u128 mod) {
    u128 res = 0;
    a %= mod;
    b %= mod;
    while (b) {
        if (b & 1) {
            res += a;
            if (res >= mod) res -= mod;
        }
        a <<= 1;
        if (a >= mod) a -= mod;
        b >>= 1;
    }
    return res;
}

// (base^exp) % mod for u128, using mulmod
u128 powmod(u128 base, u128 exp, u128 mod) {
    u128 res = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) res = mulmod(res, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return res;
}

// GCD for u128
u128 gcd(u128 a, u128 b) {
    while (b) {
        u128 t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Miller-Rabin deterministic for n < 3.18e23
bool is_prime(u128 n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;
    static const u64 bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    u128 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    for (u64 a : bases) {
        if (a >= n) break;
        u128 x = powmod(a, d, n);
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

// Random u128 in [low, high]
u128 rand_u128(u128 low, u128 high) {
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    u128 range = high - low + 1;
    u128 res = 0;
    int bits = 0;
    u128 tmp = range - 1;
    while (tmp) { ++bits; tmp >>= 1; }
    do {
        res = 0;
        for (int i = 0; i < (bits+63)/64; ++i) {
            res = (res << 64) | rng();
        }
        res = res & ((u128(1) << bits) - 1);
    } while (res >= range);
    return low + res;
}

// Pollard-Rho, returns a nontrivial factor of n
u128 pollard_rho(u128 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    u128 c = rand_u128(1, n-1);
    u128 x = rand_u128(2, n-1);
    u128 y = x;
    u128 d = 1;
    while (d == 1) {
        x = (mulmod(x, x, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        d = gcd(x > y ? x - y : y - x, n);
        if (d == n) {
            c = rand_u128(1, n-1);
            x = rand_u128(2, n-1);
            y = x;
            d = 1;
        }
    }
    return d;
}

// Trial division for small primes
const int MAXP = 1000000;
vector<u64> small_primes;
void sieve() {
    vector<bool> is_prime(MAXP+1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAXP; ++i) {
        if (is_prime[i]) {
            small_primes.push_back(i);
            for (int j = i+i; j <= MAXP; j += i)
                is_prime[j] = false;
        }
    }
}

// Factorization: fills vector with prime factors (not necessarily sorted)
void factor(u128 n, vector<u128>& factors) {
    if (n == 1) return;
    for (u64 p : small_primes) {
        if (u128(p)*p > n) break;
        while (n % p == 0) {
            factors.push_back(p);
            n /= p;
        }
    }
    if (n == 1) return;
    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }
    u128 d = pollard_rho(n);
    factor(d, factors);
    factor(n/d, factors);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    sieve();
    string line;
    while (cin >> line) {
        if (line == "0") break;
        u128 n = str_to_u128(line);
        vector<u128> factors;
        factor(n, factors);
        map<u128, int> cnt;
        for (u128 p : factors) ++cnt[p];
        vector<pair<u128, int>> out(cnt.begin(), cnt.end());
        sort(out.begin(), out.end(), [](const pair<u128,int>& a, const pair<u128,int>& b) {
            return a.first < b.first;
        });
        bool first = true;
        for (auto& pr : out) {
            if (!first) cout << ' ';
            cout << u128_to_str(pr.first) << "^" << pr.second;
            first = false;
        }
        cout << '\n';
    }
    return 0;
}
