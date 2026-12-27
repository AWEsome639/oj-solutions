#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

typedef vector<int> BigInt;
const int BASE = 1000000000;
const int WIDTH = 9;

void print(const BigInt &a) {
    if (a.empty()) {
        cout << 0 << '\n';
        return;
    }
    printf("%d", a.back());
    for (int i = (int)a.size() - 2; i >= 0; --i)
        printf("%09d", a[i]);
    putchar('\n');
}

void mul2(BigInt &a) {
    long long carry = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        long long cur = (long long)a[i] * 2 + carry;
        a[i] = int(cur % BASE);
        carry = cur / BASE;
    }
    if (carry) a.push_back((int)carry);
}

void add1(BigInt &a) {
    long long carry = 1;
    for (size_t i = 0; i < a.size(); ++i) {
        long long cur = (long long)a[i] + carry;
        a[i] = int(cur % BASE);
        carry = cur / BASE;
        if (!carry) break;
    }
    if (carry) a.push_back((int)carry);
}

void sub1(BigInt &a) {
    long long borrow = 1;
    for (size_t i = 0; i < a.size(); ++i) {
        long long cur = (long long)a[i] - borrow;
        if (cur < 0) {
            a[i] = int(cur + BASE);
            borrow = 1;
        } else {
            a[i] = int(cur);
            borrow = 0;
            break;
        }
    }
    // Remove leading zeros
    while (a.size() > 1 && a.back() == 0) a.pop_back();
}

BigInt div3(const BigInt &a) {
    BigInt res(a.size());
    long long rem = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i) {
        long long cur = rem * BASE + a[i];
        res[i] = int(cur / 3);
        rem = cur % 3;
    }
    // Remove leading zeros
    while (res.size() > 1 && res.back() == 0) res.pop_back();
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        BigInt a(1, 1); // a = 1
        for (int i = 1; i < n; ++i) mul2(a); // a = 2^(n-1)
        if (n % 2 == 0)
            add1(a); // even: +1
        else
            sub1(a); // odd: -1
        BigInt ans = div3(a);
        print(ans);
    }
    return 0;
}
