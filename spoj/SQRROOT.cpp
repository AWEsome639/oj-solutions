#include <bits/stdc++.h>
using namespace std;
struct Big {
    vector<int> d; // little endian base 1e9
    Big(long long x = 0) {
        while (x > 0) { d.push_back((int)(x % 1000000000LL)); x /= 1000000000LL; }
    }
    void trim() { while (!d.empty() && d.back() == 0) d.pop_back(); }
    bool isZero() const { return d.empty(); }
};
static Big mulSmall(const Big &a, int m) {
    Big r;
    long long carry = 0;
    r.d.resize(a.d.size());
    for (size_t i = 0; i < a.d.size(); ++i) {
        long long cur = (long long)a.d[i] * m + carry;
        r.d[i] = (int)(cur % 1000000000LL);
        carry = cur / 1000000000LL;
    }
    while (carry > 0) { r.d.push_back((int)(carry % 1000000000LL)); carry /= 1000000000LL; }
    r.trim();
    return r;
}
static Big addSmall(Big a, int v) {
    long long carry = v;
    size_t i = 0;
    while (carry > 0) {
        if (i >= a.d.size()) a.d.push_back(0);
        long long cur = (long long)a.d[i] + carry;
        a.d[i] = (int)(cur % 1000000000LL);
        carry = cur / 1000000000LL;
        ++i;
    }
    a.trim();
    return a;
}
static int cmpBig(const Big &a, const Big &b) {
    if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
    for (int i = (int)a.d.size() - 1; i >= 0; --i)
        if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
    return 0;
}
static Big subBig(const Big &a, const Big &b) {
    Big r;
    r.d.resize(a.d.size());
    long long borrow = 0;
    for (size_t i = 0; i < a.d.size(); ++i) {
        long long cur = (long long)a.d[i] - borrow - (i < b.d.size() ? b.d[i] : 0);
        if (cur < 0) { cur += 1000000000LL; borrow = 1; } else borrow = 0;
        r.d[i] = (int)cur;
    }
    r.trim();
    return r;
}
static string bigToString(const Big &a) {
    if (a.isZero()) return "0";
    string s = to_string(a.d.back());
    for (int i = (int)a.d.size() - 2; i >= 0; --i) {
        string t = to_string(a.d[i]);
        s += string(9 - t.size(), '0') + t;
    }
    return s;
}
static string bigSqrt(string s) {
    if (s.size() % 2 == 1) s = "0" + s;
    Big rem(0), root(0);
    for (size_t i = 0; i < s.size(); i += 2) {
        int pairVal = (s[i] - '0') * 10 + (s[i + 1] - '0');
        rem = addSmall(mulSmall(rem, 100), pairVal);
        Big base = mulSmall(root, 20);
        int chosen = 0;
        for (int d = 9; d >= 0; --d) {
            Big cand = addSmall(mulSmall(base, d), d * d);
            if (cmpBig(cand, rem) <= 0) { chosen = d; rem = subBig(rem, cand); break; }
        }
        root = addSmall(mulSmall(root, 10), chosen);
    }
    return bigToString(root);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string s;
        cin >> s;
        cout << bigSqrt(s) << "\n";
    }
    return 0;
}
