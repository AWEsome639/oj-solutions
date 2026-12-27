#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    vector<long long> d;
    static const long long BASE = 1000000000LL;
    BigInt() { d.push_back(0); }
    BigInt(long long x) {
        d.clear();
        if (x == 0) d.push_back(0);
        while (x > 0) {
            d.push_back(x % BASE);
            x /= BASE;
        }
    }
    void trim() {
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    BigInt operator+(const BigInt& o) const {
        BigInt r;
        r.d.clear();
        long long carry = 0;
        size_t n = max(d.size(), o.d.size());
        for (size_t i = 0; i < n || carry; ++i) {
            long long sum = carry;
            if (i < d.size()) sum += d[i];
            if (i < o.d.size()) sum += o.d[i];
            r.d.push_back(sum % BASE);
            carry = sum / BASE;
        }
        r.trim();
        return r;
    }
    BigInt operator-(const BigInt& o) const {
        BigInt r;
        r.d.clear();
        long long borrow = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            long long sub = borrow;
            if (i < o.d.size()) sub += o.d[i];
            long long cur = d[i] - sub;
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            r.d.push_back(cur);
        }
        r.trim();
        return r;
    }
    BigInt operator*(long long m) const {
        BigInt r;
        r.d.clear();
        long long carry = 0;
        for (size_t i = 0; i < d.size() || carry; ++i) {
            long long cur = carry;
            if (i < d.size()) cur += d[i] * m;
            r.d.push_back(cur % BASE);
            carry = cur / BASE;
        }
        r.trim();
        return r;
    }
    void print() const {
        printf("%lld", d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            printf("%09lld", d[i]);
        }
        printf("\n");
    }
};

int main() {
    int n;
    scanf("%d", &n);
    if (n == 1) {
        printf("1\n");
        return 0;
    }
    if (n == 2) {
        printf("5\n");
        return 0;
    }
    BigInt a1(1), a2(5);
    BigInt a3;
    for (int i = 3; i <= n; ++i) {
        a3 = a2 * 3 - a1 + BigInt(2);
        a1 = a2;
        a2 = a3;
    }
    a2.print();
    return 0;
}
