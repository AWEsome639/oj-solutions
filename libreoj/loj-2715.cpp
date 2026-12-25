#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int R = 30;
class FastOutput {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int idx;
public:
    FastOutput() : idx(0) {}
    ~FastOutput() { flush(); }
    void flush() { if (idx) { fwrite(buf, 1, idx, stdout); idx = 0; } }
    void putChar(char c) { if (idx == SZ) flush(); buf[idx++] = c; }
    void writeInt(int x) {
        if (x == 0) { putChar('0'); return; }
        char s[16]; int n = 0;
        while (x > 0) { s[n++] = char('0' + x % 10); x /= 10; }
        while (n--) putChar(s[n]);
    }
};
int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    vector<int> S(N);
    for (int i = 0; i < N; i++) scanf("%d", &S[i]);
    const ll TOTAL = 1LL << R;
    // Greedy minimal dyadic completion.
    // Positive code = an original S element (value).
    // Negative code = -(filler value + 1).
    vector<int> leaves;
    leaves.reserve((size_t)N + K + 64);
    ll P = 0;
    for (int v : S) {
        ll W = 1LL << v;
        ll Q = ((P + W - 1) / W) * W; // earliest offset >= P aligned to W
        ll x = P;
        while (x < Q) {
            ll lb = x & -x;
            int vv = __builtin_ctzll((unsigned long long)lb);
            leaves.push_back(-(vv + 1));
            x += lb;
        }
        leaves.push_back(v);
        P = Q + W;
    }
    ll x = P;
    while (x < TOTAL) {
        ll lb = x & -x;
        int vv = __builtin_ctzll((unsigned long long)lb);
        leaves.push_back(-(vv + 1));
        x += lb;
    }
    ll capacity = 0;
    for (int code : leaves) {
        if (code < 0) {
            int v = -code - 1;
            capacity += (1LL << v) - 1;
        }
    }
    ll M = (ll)N + K;
    ll L = (ll)leaves.size();
    if (M < L || M - L > capacity) return 0; // guaranteed not to happen for valid input
    ll D = M - L; // additional leaves to create by splitting filler leaves
    static FastOutput out;
    bool first = true;
    auto outVal = [&](int vv) {
        if (!first) out.putChar(' ');
        first = false;
        out.writeInt(vv);
    };
    // emit(v, cnt) outputs an in-place expansion of ONE filler leaf value v
    // into exactly cnt leaves (1 <= cnt <= 2^v), using only ZalPunch steps on
    // that filler leaf. It never modifies or reorders any original S element:
    // the whole expansion occupies the same position where that filler leaf
    // was, and S leaves are emitted separately and unchanged below.
    function<void(int, ll)> emit = [&](int v, ll cnt) {
        if (cnt == 1) { outVal(v); return; }
        ll half = 1LL << (v - 1);
        ll a = min(half, cnt - 1);
        ll b = cnt - a;
        emit(v - 1, a);
        emit(v - 1, b);
    };
    for (int code : leaves) {
        if (code > 0 || code == 0) {
            outVal(code);
        } else {
            int v = -code - 1;
            ll cap = (1LL << v) - 1;
            ll t = min(D, cap);
            D -= t;
            emit(v, 1 + t);
        }
    }
    out.putChar('\n');
    out.flush();
    return 0;
}
