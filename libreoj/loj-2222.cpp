#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) {
    a = llabs(a); b = llabs(b);
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int N;
int N2;
vector<ll> a;

void fwht() {
    for (int len = 1; len < N2; len <<= 1) {
        for (int i = 0; i < N2; i += 2 * len) {
            for (int j = i; j < i + len; ++j) {
                ll u = a[j], v = a[j + len];
                a[j] = u + v;
                a[j + len] = u - v;
            }
        }
    }
}

bool cmp(int x, int y) {
    if ((x & ~y) == 0) return x != y;
    if ((y & ~x) == 0) return false;
    for (int i = 0; i < N; ++i) {
        int bx = (x >> i) & 1, by = (y >> i) & 1;
        if (bx != by) return bx > by;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    N2 = 1 << N;
    a.assign(N2, 0);
    for (int row = 0; row < N2; ++row) {
        string s, r;
        cin >> s >> r;
        int mask = 0;
        for (int i = 0; i < N; ++i) if (s[i] == '-') mask |= 1 << i;
        // parse r multiplied by 100
        ll val = 0;
        bool neg = false;
        size_t pos = 0;
        if (r[0] == '-') { neg = true; pos = 1; }
        else if (r[0] == '+') { pos = 1; }
        ll intPart = 0;
        while (pos < r.size() && r[pos] != '.') { intPart = intPart * 10 + (r[pos] - '0'); ++pos; }
        ll frac = 0;
        int digits = 0;
        if (pos < r.size() && r[pos] == '.') {
            ++pos;
            while (pos < r.size()) { frac = frac * 10 + (r[pos] - '0'); ++pos; ++digits; }
        }
        while (digits < 2) { frac *= 10; ++digits; }
        val = intPart * 100 + frac;
        if (neg) val = -val;
        a[mask] = val;
    }
    fwht();
    ll denom = 100LL * N2;
    vector<int> order(N2);
    for (int i = 0; i < N2; ++i) order[i] = i;
    sort(order.begin(), order.end(), cmp);
    for (int idx = 0; idx < N2; ++idx) {
        int mask = order[idx];
        ll num = a[mask];
        if (num == 0) continue;
        ll g = gcdll(num, denom);
        num /= g;
        ll den = denom / g;
        if (den == 1) {
            cout << num;
        } else {
            cout << num << '/' << den;
        }
        if (mask != 0) {
            cout << ' ';
            for (int i = 0; i < N; ++i) {
                if ((mask >> i) & 1) cout << "x" << (i + 1);
            }
        }
        cout << '\n';
    }
    return 0;
}
// Time: O(2^N * N), Memory: O(2^N)
