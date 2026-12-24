#include <bits/stdc++.h>
using namespace std;
struct Big {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> d; // little-endian base 1e9
    Big(uint32_t v = 0) { if (v) d.push_back(v); }
    bool zero() const { return d.empty(); }
    void add(const Big& o) {
        size_t n = max(d.size(), o.d.size());
        d.resize(n, 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t s = (uint64_t)d[i] + (i < o.d.size() ? o.d[i] : 0u) + carry;
            d[i] = (uint32_t)(s % BASE);
            carry = s / BASE;
        }
        if (carry) d.push_back((uint32_t)carry);
    }
    string str() const {
        if (d.empty()) return "0";
        string s = to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            sprintf(buf, "%09u", d[i]);
            s += buf;
        }
        return s;
    }
};
static vector<int> trans[16];
static void gen(int mask, int nextMask, int pos, vector<int>& out) {
    if (pos == 4) { out.push_back(nextMask); return; }
    if (mask & (1 << pos)) { gen(mask, nextMask, pos + 1, out); return; }
    if (pos + 1 < 4 && !(mask & (1 << (pos + 1)))) {
        gen(mask | (1 << pos) | (1 << (pos + 1)), nextMask, pos + 2, out);
    }
    gen(mask | (1 << pos), nextMask | (1 << pos), pos + 1, out);
}
int main() {
    for (int m = 0; m < 16; ++m) gen(m, 0, 0, trans[m]);
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> W(N);
    int maxW = 0;
    for (int i = 0; i < N; ++i) { scanf("%d", &W[i]); if (W[i] > maxW) maxW = W[i]; }
    vector<Big> ans(maxW + 1);
    vector<Big> dp0(16), dp1(16);
    ans[0] = Big(1);
    dp0[0] = Big(1);
    for (int w = 1; w <= maxW; ++w) {
        for (int m = 0; m < 16; ++m) dp1[m] = Big(0);
        for (int m = 0; m < 16; ++m) {
            if (dp0[m].zero()) continue;
            for (int nm : trans[m]) dp1[nm].add(dp0[m]);
        }
        dp0.swap(dp1);
        ans[w] = dp0[0];
    }
    string out;
    for (int i = 0; i < N; ++i) {
        out += to_string(i + 1);
        out += ' ';
        out += ans[W[i]].str();
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
