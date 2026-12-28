#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdint>
using namespace std;

struct Big {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> d;
    Big(uint64_t x = 0) { while (x) { d.push_back((uint32_t)(x % BASE)); x /= BASE; } }
    static Big add(const Big& a, const Big& b) {
        Big r; size_t n = max(a.d.size(), b.d.size());
        r.d.assign(n, 0); uint64_t carry = 0;
        for (size_t i = 0; i < n; i++) {
            uint64_t s = carry + (i < a.d.size() ? a.d[i] : 0) + (i < b.d.size() ? b.d[i] : 0);
            r.d[i] = (uint32_t)(s % BASE); carry = s / BASE;
        }
        if (carry) r.d.push_back((uint32_t)carry);
        return r;
    }
    static Big mul(const Big& a, const Big& b) {
        if (a.d.empty() || b.d.empty()) return Big(0);
        vector<uint64_t> t(a.d.size() + b.d.size() + 1, 0);
        for (size_t i = 0; i < a.d.size(); i++)
            for (size_t j = 0; j < b.d.size(); j++)
                t[i + j] += (uint64_t)a.d[i] * b.d[j];
        Big r; uint64_t carry = 0;
        for (size_t i = 0; i < t.size(); i++) {
            uint64_t s = t[i] + carry;
            r.d.push_back((uint32_t)(s % BASE)); carry = s / BASE;
        }
        while (!r.d.empty() && r.d.back() == 0) r.d.pop_back();
        return r;
    }
    string str() const {
        if (d.empty()) return "0";
        string s = to_string(d.back());
        for (int i = (int)d.size() - 2; i >= 0; i--) {
            string t = to_string(d[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
};

struct Res { int s0, s1; Big w0, w1; };
vector<vector<int>> ch;

Res dfs(int u) {
    vector<Res> cr;
    for (int v : ch[u]) cr.push_back(dfs(v));
    int s0 = 0; Big w0(1);
    for (const auto& r : cr) { s0 += r.s1; w0 = Big::mul(w0, r.w1); }
    if (cr.empty()) return {0, 0, Big(1), Big(1)};
    int md = 1 << 30;
    for (const auto& r : cr) md = min(md, r.s1 - r.s0);
    int ms = 1 - md + s0, n = (int)cr.size();
    vector<Big> pref(n + 1), suff(n + 1);
    pref[0] = Big(1);
    for (int i = 0; i < n; i++) pref[i + 1] = Big::mul(pref[i], cr[i].w1);
    suff[n] = Big(1);
    for (int i = n - 1; i >= 0; i--) suff[i] = Big::mul(suff[i + 1], cr[i].w1);
    Big mw(0);
    for (int i = 0; i < n; i++) if (cr[i].s1 - cr[i].s0 == md) {
        Big term = Big::mul(pref[i], cr[i].w0);
        term = Big::mul(term, suff[i + 1]);
        mw = Big::add(mw, term);
    }
    if (s0 > ms) return {s0, s0, w0, w0};
    if (ms > s0) return {s0, ms, w0, mw};
    return {s0, s0, w0, Big::add(w0, mw)};
}

int main() {
    ios::sync_with_stdio(false);
    int n;
    while (cin >> n) {
        ch.assign(n, {});
        for (int i = 0; i < n; i++) {
            int id, k; cin >> id >> k;
            ch[id - 1].reserve(k);
            for (int j = 0; j < k; j++) { int x; cin >> x; ch[id - 1].push_back(x - 1); }
        }
        Res r = dfs(0);
        cout << r.s1 << '\n' << r.w1.str() << '\n';
    }
    return 0;
}
