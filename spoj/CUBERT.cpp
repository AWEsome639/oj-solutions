#include <bits/stdc++.h>
using namespace std;

using uint = uint32_t;
using ull = uint64_t;
const uint BASE = 1000000000;

struct BigInt {
    vector<uint> a;
    BigInt() {}
    BigInt(ull x) {
        while (x) { a.push_back(x % BASE); x /= BASE; }
        if (a.empty()) a.push_back(0);
    }
    BigInt(const string& s) {
        a.clear();
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int l = max(0, i - 9);
            a.push_back((uint)stoul(s.substr(l, i - l)));
        }
        if (a.empty()) a.push_back(0);
        trim();
    }
    void trim() {
        while (a.size() > 1 && a.back() == 0) a.pop_back();
        if (a.empty()) a.push_back(0);
    }
    bool isZero() const { return a.size() == 1 && a[0] == 0; }
    int cmp(const BigInt& o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        }
        return 0;
    }
    bool operator<=(const BigInt& o) const { return cmp(o) <= 0; }
    BigInt add(const BigInt& o) const {
        BigInt r;
        ull carry = 0;
        size_t n = max(a.size(), o.a.size());
        r.a.resize(n);
        for (size_t i = 0; i < n; ++i) {
            ull x = carry;
            if (i < a.size()) x += a[i];
            if (i < o.a.size()) x += o.a[i];
            r.a[i] = (uint)(x % BASE);
            carry = x / BASE;
        }
        if (carry) r.a.push_back((uint)carry);
        r.trim();
        return r;
    }
    BigInt sub(const BigInt& o) const { // assume *this >= o
        BigInt r;
        ull borrow = 0;
        r.a.resize(a.size());
        for (size_t i = 0; i < a.size(); ++i) {
            ull x = a[i];
            ull y = (i < o.a.size()) ? o.a[i] : 0;
            if (borrow) {
                if (x == 0) { x = BASE - 1; borrow = 1; }
                else { --x; borrow = 0; }
            }
            if (x < y) { x += BASE; borrow = 1; }
            r.a[i] = (uint)(x - y);
        }
        r.trim();
        return r;
    }
    BigInt mul(const BigInt& o) const {
        if (isZero() || o.isZero()) return BigInt(0);
        BigInt r;
        r.a.assign(a.size() + o.a.size(), 0);
        for (size_t i = 0; i < a.size(); ++i) {
            ull carry = 0;
            for (size_t j = 0; j < o.a.size(); ++j) {
                ull cur = (ull)a[i] * o.a[j] + r.a[i + j] + carry;
                r.a[i + j] = (uint)(cur % BASE);
                carry = cur / BASE;
            }
            size_t k = i + o.a.size();
            while (carry) {
                ull cur = (ull)r.a[k] + carry;
                r.a[k] = (uint)(cur % BASE);
                carry = cur / BASE;
                ++k;
            }
        }
        r.trim();
        return r;
    }
    BigInt div2() const {
        BigInt r;
        r.a.resize(a.size());
        ull carry = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            ull cur = carry * BASE + a[i];
            r.a[i] = (uint)(cur / 2);
            carry = cur % 2;
        }
        r.trim();
        return r;
    }
    BigInt mulSmall(uint x) const {
        if (x == 0) return BigInt(0);
        BigInt r;
        ull carry = 0;
        r.a.resize(a.size());
        for (size_t i = 0; i < a.size(); ++i) {
            ull cur = (ull)a[i] * x + carry;
            r.a[i] = (uint)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) { r.a.push_back((uint)(carry % BASE)); carry /= BASE; }
        r.trim();
        return r;
    }
    string toString() const {
        if (isZero()) return "0";
        string s = to_string(a.back());
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            string t = to_string(a[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
};

BigInt pow10(int n) {
    BigInt r(1);
    for (int i = 0; i < n; ++i) r = r.mulSmall(10);
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    string line;
    getline(cin, line); // consume rest of first line
    for (int tc = 0; tc < t; ++tc) {
        string s;
        while (cin >> s) {
            if (!s.empty()) break;
        }
        BigInt N(s);
        BigInt M = N.mul(pow10(30));
        BigInt low(0), high = pow10(61); // 10^61
        while (low.cmp(high) < 0) {
            BigInt mid = low.add(high).add(BigInt(1)).div2();
            BigInt cube = mid.mul(mid).mul(mid);
            if (cube <= M) low = mid;
            else high = mid.sub(BigInt(1));
        }
        BigInt c = low;
        string str = c.toString();
        if (str.size() <= 10) {
            str = string(11 - str.size(), '0') + str;
        }
        string intpart = str.substr(0, str.size() - 10);
        string frac = str.substr(str.size() - 10);
        string rootStr = intpart + "." + frac;
        int sum = 0;
        for (char ch : rootStr) {
            if (ch >= '0' && ch <= '9') sum += ch - '0';
        }
        cout << (sum % 10) << " " << rootStr << "\n";
    }
    return 0;
}
