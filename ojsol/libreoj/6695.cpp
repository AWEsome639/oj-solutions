// LOJ #6695 天气之子 Tenki
// f(1)=1, f(2)=3; for x>2: f(x)=x + 2^{1+floor(log2(x-2))}
// n up to 10^1000, plain decimal big integer, no compression.
#include <bits/stdc++.h>
using namespace std;

typedef vector<int> Big; // least significant digit first, base 10

Big dec(const string &s) {
    Big a;
    for (int i = (int)s.size() - 1; i >= 0; --i)
        a.push_back(s[i] - '0');
    while (a.size() > 1 && a.back() == 0) a.pop_back();
    return a;
}

int cmp(const Big &a, const Big &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = (int)a.size() - 1; i >= 0; --i)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}

Big mul2(const Big &a) {
    Big r(a.size());
    int carry = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        int v = a[i] * 2 + carry;
        r[i] = v % 10;
        carry = v / 10;
    }
    if (carry) r.push_back(carry);
    return r;
}

Big add(const Big &a, const Big &b) {
    Big r(max(a.size(), b.size()));
    int carry = 0;
    for (size_t i = 0; i < r.size(); ++i) {
        int v = carry;
        if (i < a.size()) v += a[i];
        if (i < b.size()) v += b[i];
        r[i] = v % 10;
        carry = v / 10;
    }
    if (carry) r.push_back(carry);
    return r;
}

Big sub2(Big a) { // a - 2, a >= 2
    int carry = 2;
    for (size_t i = 0; i < a.size() && carry; ++i) {
        int v = a[i] - carry;
        if (v < 0) { v += 10; carry = 1; } else carry = 0;
        a[i] = v;
    }
    while (a.size() > 1 && a.back() == 0) a.pop_back();
    return a;
}

string toStr(const Big &a) {
    string s;
    for (int i = (int)a.size() - 1; i >= 0; --i)
        s.push_back(char('0' + a[i]));
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;

    if (s == "1") { cout << 1 << '\n'; return 0; }
    if (s == "2") { cout << 3 << '\n'; return 0; }

    Big n = dec(s);
    Big y = sub2(n); // y = n - 2

    Big pow = {1}; // 2^k
    while (true) {
        Big t = mul2(pow);
        if (cmp(t, y) <= 0) pow = t;
        else break;
    }
    Big p = mul2(pow); // 2^{k+1}
    Big ans = add(n, p);
    cout << toStr(ans) << '\n';
    return 0;
}
