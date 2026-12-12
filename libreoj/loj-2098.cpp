#include <bits/stdc++.h>
using namespace std;

// ---------- big integer (non-negative, base 1e9) ----------
struct BigInt {
    static const int BASE = 1000000000;
    vector<int> v; // little-endian
    BigInt() {}
    BigInt(const string &s) {
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int j = max(0, i - 9);
            v.push_back(stoi(s.substr(j, i - j)));
        }
        while (v.size() > 1 && v.back() == 0) v.pop_back();
    }
    void trim() { while (v.size() > 1 && v.back() == 0) v.pop_back(); }
    bool isZero() const { return v.size() == 1 && v[0] == 0; }

    BigInt addSmall(int x) const {
        BigInt r = *this;
        long long carry = x;
        for (size_t i = 0; i < r.v.size() && carry; ++i) {
            carry += r.v[i];
            r.v[i] = (int)(carry % BASE);
            carry /= BASE;
        }
        while (carry) { r.v.push_back((int)(carry % BASE)); carry /= BASE; }
        return r;
    }

    BigInt mulSmall(int x) const {
        if (x == 0) return BigInt("0");
        BigInt r;
        long long carry = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            carry += (long long)v[i] * x;
            r.v.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        while (carry) { r.v.push_back((int)(carry % BASE)); carry /= BASE; }
        r.trim();
        return r;
    }

    BigInt mulBig(const BigInt &o) const {
        BigInt r;
        r.v.assign(v.size() + o.v.size(), 0);
        for (size_t i = 0; i < v.size(); ++i) {
            long long carry = 0;
            for (size_t j = 0; j < o.v.size(); ++j) {
                long long cur = r.v[i + j] + (long long)v[i] * o.v[j] + carry;
                r.v[i + j] = (int)(cur % BASE);
                carry = cur / BASE;
            }
            if (carry) r.v[i + o.v.size()] += (int)carry;
        }
        r.trim();
        return r;
    }

    int divSmall(int x) { // exact division, return remainder
        long long rem = 0;
        for (int i = (int)v.size() - 1; i >= 0; --i) {
            long long cur = rem * BASE + v[i];
            v[i] = (int)(cur / x);
            rem = cur % x;
        }
        trim();
        return (int)rem;
    }

    BigInt add(const BigInt &o) const {
        BigInt r;
        long long carry = 0;
        size_t i = 0;
        while (i < v.size() || i < o.v.size() || carry) {
            long long cur = carry;
            if (i < v.size()) cur += v[i];
            if (i < o.v.size()) cur += o.v[i];
            r.v.push_back((int)(cur % BASE));
            carry = cur / BASE;
            ++i;
        }
        return r;
    }

    string toString() const {
        if (v.empty()) return "0";
        string s = to_string(v.back());
        for (int i = (int)v.size() - 2; i >= 0; --i) {
            string part = to_string(v[i]);
            s += string(9 - part.size(), '0') + part;
        }
        return s;
    }
};

// decimal string subtraction a - b, assuming a >= b; returns small integer diff
int subtractSmall(const string &a, const string &b) {
    string x = a, y = b;
    reverse(x.begin(), x.end());
    reverse(y.begin(), y.end());
    vector<int> res(x.size(), 0);
    for (size_t i = 0; i < x.size(); ++i) {
        int d = x[i] - '0';
        if (i < y.size()) d -= y[i] - '0';
        if (d < 0) { d += 10; res[i + 1]--; }
        res[i] += d;
    }
    int val = 0, mul = 1;
    for (size_t i = 0; i < x.size(); ++i) {
        val += res[i] * mul;
        mul *= 10;
    }
    return val;
}

// 2x2 matrix modulo MOD
const int MOD = 3389;
struct Mat { int a[2][2]; };
Mat matMul(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
            z.a[i][j] = 0;
            for (int k = 0; k < 2; ++k)
                z.a[i][j] = (z.a[i][j] + (long long)x.a[i][k] * y.a[k][j]) % MOD;
        }
    return z;
}

Mat matPowDecimal(const Mat &A, const string &exp) {
    Mat res = {{{1, 0}, {0, 1}}};
    Mat digit[10];
    digit[0] = res;
    for (int d = 1; d <= 9; ++d) digit[d] = matMul(digit[d - 1], A);
    for (char c : exp) {
        // res = res^10 * digit[c]
        Mat p = res;
        p = matMul(p, p);
        Mat p4 = matMul(p, p);
        Mat p8 = matMul(p4, p4);
        Mat p10 = matMul(p8, p);
        res = matMul(p10, digit[c - '0']);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string nStr, mStr;
    int t;
    cin >> nStr >> t >> mStr;

    int d = subtractSmall(nStr, mStr); // n - m, <= 5

    const int C = 1234, E = 5678;
    Mat A = {{{C % MOD, E % MOD}, {0, 1}}};
    Mat P = matPowDecimal(A, mStr);
    // a_0 = 1, state vector (1, 1)
    int am = (P.a[0][0] * 1 + P.a[0][1] * 1) % MOD;

    vector<int> a(d + 1);
    a[0] = am;
    for (int r = 1; r <= d; ++r)
        a[r] = ((long long)C * a[r - 1] + E) % MOD;

    BigInt m(mStr);
    BigInt comb("1");
    BigInt ans("0");
    BigInt tpow("1");

    for (int r = 0; r <= d; ++r) {
        if (r > 0) {
            // comb[r] = comb[r-1] * (m + r) / r
            BigInt mr = m.addSmall(r);
            comb = comb.mulBig(mr);
            comb.divSmall(r);
            tpow = tpow.mulSmall(t);
        }
        BigInt term = comb.mulSmall(a[r]);
        term = term.mulBig(tpow);
        ans = ans.add(term);
    }

    cout << ans.toString() << '\n';
    return 0;
}
