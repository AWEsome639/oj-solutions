#include <bits/stdc++.h>
using namespace std;
static const unsigned int BASE = 1000000000U;

struct Big {
    vector<unsigned int> a;
    Big(unsigned int v = 0) { if (v) a.push_back(v); }
    void trim() { while (a.size() > 1 && a.back() == 0) a.pop_back(); }
    bool isZero() const { return a.empty(); }
    void addSmall(unsigned int v) {
        if (v == 0) return;
        unsigned long long carry = v;
        for (size_t i = 0; i < a.size() && carry; i++) {
            unsigned long long s = (unsigned long long)a[i] + carry;
            a[i] = (unsigned int)(s % BASE);
            carry = s / BASE;
        }
        while (carry) { a.push_back((unsigned int)(carry % BASE)); carry /= BASE; }
        if (a.empty()) a.push_back(0);
    }
    void add(const Big &b) {
        size_t n = max(a.size(), b.a.size());
        a.resize(n, 0);
        unsigned long long carry = 0;
        for (size_t i = 0; i < n; i++) {
            unsigned long long s = carry + a[i] + (i < b.a.size() ? b.a[i] : 0);
            if (s >= BASE) { s -= BASE; carry = 1; } else carry = 0;
            a[i] = (unsigned int)s;
        }
        if (carry) a.push_back(1);
    }
    void mulSmall(unsigned int m) {
        if (a.empty()) return;
        unsigned long long carry = 0;
        for (size_t i = 0; i < a.size(); i++) {
            unsigned long long p = (unsigned long long)a[i] * m + carry;
            a[i] = (unsigned int)(p % BASE);
            carry = p / BASE;
        }
        while (carry) { a.push_back((unsigned int)(carry % BASE)); carry /= BASE; }
        trim();
    }
    void divSmall(unsigned int d) {
        if (a.empty()) return;
        if (d == 2 || d == 4 || d == 8 || d == 16) {
            int sh = (d == 2 ? 1 : d == 4 ? 2 : d == 8 ? 3 : 4);
            unsigned int rem = 0;
            for (int i = (int)a.size() - 1; i >= 0; i--) {
                unsigned int cur = (unsigned int)(((unsigned long long)rem * BASE + a[i]) >> sh);
                rem = (unsigned int)(((unsigned long long)rem * BASE + a[i]) & (d - 1));
                a[i] = cur;
            }
            trim();
            return;
        }
        switch (d) {
            case 3: divConst<3>(); return;
            case 5: divConst<5>(); return;
            case 6: divConst<6>(); return;
            case 7: divConst<7>(); return;
            case 9: divConst<9>(); return;
            case 10: divConst<10>(); return;
            case 11: divConst<11>(); return;
            case 12: divConst<12>(); return;
            case 13: divConst<13>(); return;
            case 14: divConst<14>(); return;
            case 15: divConst<15>(); return;
            default: break;
        }
        unsigned long long rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; i--) {
            unsigned long long cur = rem * BASE + a[i];
            a[i] = (unsigned int)(cur / d);
            rem = cur % d;
        }
        trim();
    }
    template<unsigned int D>
    void divConst() {
        unsigned long long rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; i--) {
            unsigned long long cur = rem * BASE + a[i];
            a[i] = (unsigned int)(cur / D);
            rem = cur % D;
        }
        trim();
    }
    void print() const {
        if (a.empty()) { printf("0\n"); return; }
        printf("%u", a.back());
        for (int i = (int)a.size() - 2; i >= 0; i--) printf("%09u", a[i]);
        printf("\n");
    }
};

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    if (k == 1) {
        if (n == 1) printf("1\n");
        else printf("Poor E.S.!\n");
        return 0;
    }
    if (k == 2) {
        if (n <= 2) { printf("1\n"); return 0; }
        Big ans(1);
        for (int i = 1; i <= n - 2; i++) ans.mulSmall(2);
        ans.print();
        return 0;
    }
    Big x(1), y(1);
    unsigned int d = (unsigned int)(k - 1);
    for (int i = 2; i <= n; i++) {
        Big t = y;
        t.addSmall(d - 1);
        t.divSmall(d);
        x = t;
        y.add(x);
    }
    x.print();
    return 0;
}
