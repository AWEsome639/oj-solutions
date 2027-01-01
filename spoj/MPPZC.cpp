#include <bits/stdc++.h>
using namespace std;

// big integer, little-endian decimal digits
typedef vector<int> Big;

static void norm(Big &v) {
    while (v.size() > 1 && v.back() == 0) v.pop_back();
}

static int cmp(const Big &a, const Big &b) {
    if (a.size() != b.size()) return a.size() > b.size() ? 1 : -1;
    for (int i = (int)a.size() - 1; i >= 0; --i)
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    return 0;
}

static Big mulDigit(const Big &v, int d) {
    Big r;
    long long carry = 0;
    for (int x : v) {
        long long cur = (long long)x * d + carry;
        r.push_back((int)(cur % 10));
        carry = cur / 10;
    }
    while (carry) { r.push_back((int)(carry % 10)); carry /= 10; }
    norm(r);
    return r;
}

static Big mul10(const Big &v) {
    Big r;
    r.push_back(0);
    for (int x : v) r.push_back(x);
    norm(r);
    return r;
}

static Big addDigit(const Big &v, int d) {
    Big r = v;
    int carry = d;
    for (int i = 0; i < (int)r.size() && carry; ++i) {
        int cur = r[i] + carry;
        r[i] = cur % 10;
        carry = cur / 10;
    }
    while (carry) { r.push_back(carry % 10); carry /= 10; }
    norm(r);
    return r;
}

static Big sub(const Big &a, const Big &b) { // a >= b
    Big r;
    int borrow = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        int av = a[i] - borrow;
        int bv = i < (int)b.size() ? b[i] : 0;
        if (av < bv) { av += 10; borrow = 1; } else borrow = 0;
        r.push_back(av - bv);
    }
    norm(r);
    return r;
}

static Big sqrtFloor(const string &s) {
    Big rem;          // remainder
    Big root;         // root (old root while processing a group)

    // split into 2-digit groups from the left
    vector<int> groups;
    int start = 0;
    if (s.size() % 2 == 1) {
        groups.push_back(s[0] - '0');
        start = 1;
    }
    for (int i = start; i < (int)s.size(); i += 2)
        groups.push_back((s[i] - '0') * 10 + (s[i + 1] - '0'));

    for (int g : groups) {
        // cand = rem*100 + g
        Big cand = mul10(mul10(rem));
        cand = addDigit(cand, g);

        int best = 0;
        Big term;
        for (int d = 9; d >= 0; --d) {
            Big t = mulDigit(root, 20);   // 20*root
            t = addDigit(t, d);           // 20*root + d
            Big u = mulDigit(t, d);       // (20*root+d)*d
            if (cmp(u, cand) <= 0) { best = d; term = u; break; }
        }
        root = addDigit(mul10(root), best);
        rem = sub(cand, term);
    }
    if (root.empty()) root.push_back(0);
    return root;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        Big r = sqrtFloor(s);
        for (int i = (int)r.size() - 1; i >= 0; --i) cout << r[i];
        cout << '\n';
    }
    return 0;
}
