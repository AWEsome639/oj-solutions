#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const long long BASE = 1000000000LL;
    vector<int> d;

    BigInt(long long v = 0) {
        if (v == 0) {
            d.push_back(0);
            return;
        }
        while (v > 0) {
            d.push_back((int)(v % BASE));
            v /= BASE;
        }
    }

    void trim() {
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }

    void mulSmall(long long m) {
        long long carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            carry += (long long)d[i] * m;
            d[i] = (int)(carry % BASE);
            carry /= BASE;
        }
        while (carry > 0) {
            d.push_back((int)(carry % BASE));
            carry /= BASE;
        }
    }

    void divSmall(long long m) {
        long long rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            long long cur = rem * BASE + d[i];
            d[i] = (int)(cur / m);
            rem = cur % m;
        }
        trim();
    }

    void print() const {
        printf("%d", d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            printf("%09d", d[i]);
        }
        printf("\n");
    }
};

int main() {
    int n;
    scanf("%d", &n);

    BigInt ans(1);
    for (int k = 1; k <= n; ++k) {
        ans.mulSmall(4LL * k - 2);
        ans.divSmall(k + 1);
    }
    ans.print();
    return 0;
}
