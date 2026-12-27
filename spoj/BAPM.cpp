#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int64 mul_mod(int64 a, int64 b, int64 mod) {
    return (int64)((i128)a * b % mod);
}

int64 pow_mod(int64 a, int64 e, int64 mod) {
    int64 res = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) res = mul_mod(res, a, mod);
        a = mul_mod(a, a, mod);
        e >>= 1;
    }
    return res;
}

bool is_prime(int64 n) {
    if (n < 2) return false;
    for (int64 p : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        if (n % p == 0) return n == p;
    }
    int64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (int64 a : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        if (a >= n) continue;
        int64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                comp = false;
                break;
            }
        }
        if (comp) return false;
    }
    return true;
}

int64 pollard_rho(int64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        int64 c = (int64)(rng() % (n - 1)) + 1;
        int64 x = (int64)(rng() % n) + 1;
        int64 y = x;
        int64 d = 1;
        auto f = [&](int64 v) {
            return (mul_mod(v, v, n) + c) % n;
        };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = std::gcd(llabs(x - y), n);
        }
        if (d != n) return d;
    }
}

void factor(int64 n, vector<int64>& fac) {
    if (n == 1) return;
    if (is_prime(n)) {
        fac.push_back(n);
        return;
    }
    int64 d = pollard_rho(n);
    factor(d, fac);
    factor(n / d, fac);
}

int64 gcd_int64(int64 a, int64 b) {
    while (b) {
        int64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int64 x, a, y, b;
        cin >> x >> a >> y >> b;
        if (x == 1 && y == 1) {
            cout << "Yes\n";
            continue;
        }
        if (x == 1) {
            cout << (b == 0 ? "Yes\n" : "No\n");
            continue;
        }
        if (y == 1) {
            cout << (a == 0 ? "Yes\n" : "No\n");
            continue;
        }
        if (a == 0 && b == 0) {
            cout << "Yes\n";
            continue;
        }
        if (a == 0 || b == 0) {
            cout << "No\n";
            continue;
        }
        // factor x and y
        vector<int64> fx, fy;
        factor(x, fx);
        factor(y, fy);
        map<int64,int> cx, cy;
        for (int64 p : fx) cx[p]++;
        for (int64 p : fy) cy[p]++;
        // compute gx = gcd of exponents in x
        int64 gx = 0;
        for (auto &kv : cx) {
            gx = gcd_int64(gx, kv.second);
        }
        int64 gy = 0;
        for (auto &kv : cy) {
            gy = gcd_int64(gy, kv.second);
        }
        // compute rx = product p^(e/gx)
        int64 rx = 1;
        for (auto &kv : cx) {
            int e = kv.second / gx;
            for (int i = 0; i < e; i++) rx *= kv.first;
        }
        int64 ry = 1;
        for (auto &kv : cy) {
            int e = kv.second / gy;
            for (int i = 0; i < e; i++) ry *= kv.first;
        }
        if (rx != ry) {
            cout << "No\n";
            continue;
        }
        i128 lhs = (i128)gx * a;
        i128 rhs = (i128)gy * b;
        cout << (lhs == rhs ? "Yes\n" : "No\n");
    }
    return 0;
}
