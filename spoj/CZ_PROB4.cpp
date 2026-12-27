#include <bits/stdc++.h>
using namespace std;

// BigInt: non-negative, base 1e9, little-endian
struct BigInt {
    static const int BASE = 1000000000;
    static const int WIDTH = 9;
    vector<int> v;

    BigInt(long long x = 0) { // construct from integer
        if (x == 0) v.push_back(0);
        else while (x) { v.push_back(x % BASE); x /= BASE; }
    }

    void trim() {
        while (v.size() > 1 && v.back() == 0) v.pop_back();
    }

    // Add another BigInt
    BigInt& operator+=(const BigInt& b) {
        int n = max(v.size(), b.v.size());
        v.resize(n, 0);
        long long carry = 0;
        for (int i = 0; i < n; ++i) {
            long long sum = (long long)v[i] + (i < b.v.size() ? b.v[i] : 0) + carry;
            v[i] = sum % BASE;
            carry = sum / BASE;
        }
        if (carry) v.push_back(carry);
        return *this;
    }

    // Multiply by small integer
    BigInt& operator*=(long long b) {
        long long carry = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            long long prod = (long long)v[i] * b + carry;
            v[i] = prod % BASE;
            carry = prod / BASE;
        }
        while (carry) {
            v.push_back(carry % BASE);
            carry /= BASE;
        }
        trim();
        return *this;
    }

    // Divide by small integer
    BigInt& operator/=(long long b) {
        long long rem = 0;
        for (int i = (int)v.size() - 1; i >= 0; --i) {
            long long cur = v[i] + rem * BASE;
            v[i] = cur / b;
            rem = cur % b;
        }
        trim();
        return *this;
    }

    // Output
    void print() const {
        printf("%d", v.empty() ? 0 : v.back());
        for (int i = (int)v.size() - 2; i >= 0; --i)
            printf("%09d", v[i]);
        printf("\n");
    }
};

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, k;
        scanf("%d%d", &n, &k);
        int m = min(n, k);
        BigInt sum = 1;
        BigInt C = 1;
        for (int i = 1; i <= m; ++i) {
            C *= (k - i + 1);
            C /= i;
            sum += C;
        }
        sum.print();
    }
    return 0;
}
