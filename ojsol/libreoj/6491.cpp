#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;

static u64 EXP_N;          // exponent n
static u64 LIM = 2000000;  // precompute phi prefix up to this
static vector<u64> pre;    // pre[x] = sum_{i<=x} phi(i)
static unordered_map<u64, u64> memo;

static u64 powmod(u64 b, u64 e) {
    u64 r = 1;
    while (e) {
        if (e & 1) r = r * b;
        b = b * b;
        e >>= 1;
    }
    return r;
}

static u64 S(u64 x) {
    if (x <= LIM) return pre[x];
    auto it = memo.find(x);
    if (it != memo.end()) return it->second;
    u64 a = x, b = x + 1;
    if (a & 1) swap(a, b);
    a /= 2;
    u64 res = a * b;
    for (u64 i = 2; i <= x; ) {
        u64 q = x / i;
        u64 r = x / q;
        res -= S(q) * (r - i + 1);
        i = r + 1;
    }
    memo[x] = res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    u64 m;
    cin >> EXP_N >> m;

    pre.assign(LIM + 1, 0);
    vector<int> phi(LIM + 1);
    for (int i = 0; i <= (int)LIM; ++i) phi[i] = i;
    for (int i = 2; i <= (int)LIM; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= (int)LIM; j += i)
                phi[j] = phi[j] / i * (i - 1);
        }
    }
    for (int i = 1; i <= (int)LIM; ++i) pre[i] = pre[i - 1] + (u64)phi[i];

    u64 ans = 0;
    for (u64 l = 1; l <= m; ) {
        u64 q = m / l;
        u64 r = m / q;
        u64 ph = S(r) - S(l - 1);
        ans += powmod(q, EXP_N) * ph;
        l = r + 1;
    }
    cout << ans << '\n';
    return 0;
}
