#include <bits/stdc++.h>
using namespace std;

static vector<int> to_mag(const string& s) {
    int n = (int)s.size();
    vector<int> bits(n);
    for (int i = 0; i < n; ++i) bits[i] = s[n-1-i] - '0';
    if (s[0] == '0') return bits;
    // two's complement negation: flip all bits, add 1
    for (int i = 0; i < n; ++i) bits[i] ^= 1;
    int carry = 1;
    for (int i = 0; i < n && carry; ++i) {
        int sum = bits[i] + carry;
        bits[i] = sum & 1;
        carry = sum >> 1;
    }
    if (carry) bits.push_back(1);
    return bits;
}

static vector<int> multiply_mag(const vector<int>& a, const vector<int>& b) {
    int n = (int)a.size(), m = (int)b.size();
    vector<int> res(n + m + 2, 0);
    for (int i = 0; i < n; ++i) {
        if (!a[i]) continue;
        for (int j = 0; j < m; ++j) {
            if (b[j]) res[i+j] += 1;
        }
    }
    for (int i = 0; i < (int)res.size() - 1; ++i) {
        res[i+1] += res[i] / 2;
        res[i] %= 2;
    }
    while (res.size() > 1 && res.back() == 0) res.pop_back();
    return res;
}

static int compare_mag(const vector<int>& a, const vector<int>& b) {
    // returns 1 if a > b, -1 if a < b, 0 if equal
    int la = (int)a.size(), lb = (int)b.size();
    if (la != lb) return la > lb ? 1 : -1;
    for (int i = la - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static string to_bin(const vector<int>& mag, int n, bool negative) {
    if (mag.empty() || (mag.size() == 1 && mag[0] == 0)) {
        return string(n, '0');
    }
    if (!negative) {
        string out(n, '0');
        for (int i = 0; i < n && i < (int)mag.size(); ++i) {
            out[n-1-i] = mag[i] ? '1' : '0';
        }
        return out;
    }
    // negative: compute two's complement of mag in n bits
    vector<int> bits(n, 0);
    for (int i = 0; i < n && i < (int)mag.size(); ++i) bits[i] = mag[i];
    for (int i = 0; i < n; ++i) bits[i] ^= 1;
    int carry = 1;
    for (int i = 0; i < n && carry; ++i) {
        int sum = bits[i] + carry;
        bits[i] = sum & 1;
        carry = sum >> 1;
    }
    string out(n, '0');
    for (int i = 0; i < n; ++i) out[n-1-i] = bits[i] ? '1' : '0';
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n && n != 0) {
        string s1, s2;
        cin >> s1 >> s2;
        vector<int> mag1 = to_mag(s1);
        vector<int> mag2 = to_mag(s2);
        vector<int> prod = multiply_mag(mag1, mag2);
        bool sign1 = (s1[0] == '1');
        bool sign2 = (s2[0] == '1');
        bool signProd = sign1 ^ sign2;
        bool zero = (prod.size() == 1 && prod[0] == 0);
        if (zero) {
            cout << string(n, '0') << "\n";
            continue;
        }
        // build limits
        vector<int> posMax(n, 0);
        for (int i = 0; i < n-1; ++i) posMax[i] = 1;
        vector<int> negMax(n, 0);
        negMax[n-1] = 1;
        bool overflow = false;
        if (!signProd) {
            if (compare_mag(prod, posMax) > 0) overflow = true;
        } else {
            if (compare_mag(prod, negMax) > 0) overflow = true;
        }
        if (overflow) {
            cout << "overflow\n";
        } else {
            cout << to_bin(prod, n, signProd) << "\n";
        }
    }
    return 0;
}
