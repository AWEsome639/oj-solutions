#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const int BASE = 1000000000;
    vector<int> digits; // little endian, each digit 0..BASE-1

    BigInt() : digits(1, 0) {}
    BigInt(long long v) {
        if (v == 0) digits.push_back(0);
        while (v > 0) {
            digits.push_back(v % BASE);
            v /= BASE;
        }
    }

    void normalize() {
        while (digits.size() > 1 && digits.back() == 0) digits.pop_back();
    }

    void mulSmall(int m) {
        long long carry = 0;
        for (size_t i = 0; i < digits.size(); ++i) {
            long long cur = (long long)digits[i] * m + carry;
            digits[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) {
            digits.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        normalize();
    }

    void add(const BigInt& other) {
        size_t n = max(digits.size(), other.digits.size());
        digits.resize(n, 0);
        long long carry = 0;
        for (size_t i = 0; i < n; ++i) {
            long long a = (i < digits.size()) ? digits[i] : 0;
            long long b = (i < other.digits.size()) ? other.digits[i] : 0;
            long long cur = a + b + carry;
            digits[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) {
            digits.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        normalize();
    }

    string toString() const {
        stringstream ss;
        ss << digits.back();
        for (int i = (int)digits.size() - 2; i >= 0; --i) {
            ss << setw(9) << setfill('0') << digits[i];
        }
        return ss.str();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    BigInt C(1), S(1);

    for (char ch : s) {
        if (ch == 'L') {
            S.mulSmall(2);
        } else if (ch == 'R') {
            S.mulSmall(2);
            S.add(C);
        } else if (ch == 'P') {
            // nothing
        } else if (ch == '*') {
            // S_new = 5*S + C
            S.mulSmall(5);
            S.add(C);
            // C_new = 3*C
            C.mulSmall(3);
        }
    }

    cout << S.toString() << "\n";
    return 0;
}
