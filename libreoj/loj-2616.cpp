#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll BASE = 1000000000LL;

struct Big {
    vector<uint32_t> a;
    Big() {}
    Big(ll x) {
        if (x == 0) a.push_back(0);
        else while (x) { a.push_back((uint32_t)(x % BASE)); x /= BASE; }
    }
    bool zero() const { return a.size() == 1 && a[0] == 0; }
    void trim() { while (a.size() > 1 && a.back() == 0) a.pop_back(); }
    int cmp(const Big &o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (int i = (int)a.size() - 1; i >= 0; i--)
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        return 0;
    }
    Big add(const Big &o) const {
        Big r;
        r.a.resize(max(a.size(), o.a.size()));
        ll carry = 0;
        for (size_t i = 0; i < r.a.size(); i++) {
            ll s = carry;
            if (i < a.size()) s += a[i];
            if (i < o.a.size()) s += o.a[i];
            r.a[i] = (uint32_t)(s % BASE);
            carry = s / BASE;
        }
        if (carry) r.a.push_back((uint32_t)carry);
        return r;
    }
    Big sub(const Big &o) const { // assume *this >= o
        Big r;
        r.a.resize(a.size());
        ll borrow = 0;
        for (size_t i = 0; i < a.size(); i++) {
            ll s = a[i] - borrow;
            if (i < o.a.size()) s -= o.a[i];
            if (s < 0) { s += BASE; borrow = 1; } else borrow = 0;
            r.a[i] = (uint32_t)s;
        }
        r.trim();
        return r;
    }
    Big mulSmall(ll x) const {
        Big r;
        if (x == 0) { r.a.push_back(0); return r; }
        ll carry = 0;
        for (size_t i = 0; i < a.size(); i++) {
            ll s = a[i] * x + carry;
            r.a.push_back((uint32_t)(s % BASE));
            carry = s / BASE;
        }
        while (carry) { r.a.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
        return r;
    }
    uint32_t divSmall(uint32_t p) {
        uint64_t rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; i--) {
            uint64_t cur = rem * BASE + a[i];
            a[i] = (uint32_t)(cur / p);
            rem = cur % p;
        }
        trim();
        return (uint32_t)rem;
    }
    uint32_t modSmall(uint32_t p) const {
        uint64_t rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; i--)
            rem = (rem * BASE + a[i]) % p;
        return (uint32_t)rem;
    }
    string str() const {
        if (zero()) return "0";
        string s = to_string(a.back());
        for (int i = (int)a.size() - 2; i >= 0; i--) {
            string t = to_string(a[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
    int digits() const { return (int)str().size(); }
};

int main() {
    int n;
    scanf("%d", &n);
    Big num(0), den(1);
    for (int i = 1; i <= n; i++) {
        // add n / i
        Big nn = num.mulSmall(i);
        Big add = den.mulSmall(n);
        num = nn.add(add);
        den = den.mulSmall(i);
        // reduce by primes of i
        int x = i;
        for (int p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                while (x % p == 0 && den.modSmall((uint32_t)p) == 0 &&
                       num.modSmall((uint32_t)p) == 0) {
                    den.divSmall((uint32_t)p);
                    num.divSmall((uint32_t)p);
                }
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) {
            while (den.modSmall((uint32_t)x) == 0 && num.modSmall((uint32_t)x) == 0) {
                den.divSmall((uint32_t)x);
                num.divSmall((uint32_t)x);
            }
        }
    }
    if (den.zero() || den.a.size() == 1 && den.a[0] == 1) {
        printf("%s\n", num.str().c_str());
        return 0;
    }
    ll lo = 0, hi = (ll)n * 100 + 10;
    ll q = 0;
    while (lo <= hi) {
        ll mid = (lo + hi) / 2;
        Big prod = den.mulSmall(mid);
        if (prod.cmp(num) <= 0) { q = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    Big r = num.sub(den.mulSmall(q));
    Big d = den;
    int W = max(r.digits(), d.digits());
    string qs = to_string(q);
    int prefix = (int)qs.size() + 1;
    string top = string(prefix, ' ') + string(W - r.digits(), ' ') + r.str();
    string mid = qs + " " + string(W, '-');
    string bot = string(prefix, ' ') + string(W - d.digits(), ' ') + d.str();
    printf("%s\n%s\n%s\n", top.c_str(), mid.c_str(), bot.c_str());
    return 0;
}
// Time: O(n^2 log n), Memory: O(n)
