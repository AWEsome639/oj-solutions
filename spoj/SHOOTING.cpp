#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Big {
    static const uint32_t BASE = 1000000000u;
    int sign; // -1,0,1
    vector<uint32_t> d; // little endian base 1e9
    Big() : sign(0) {}
    explicit Big(ll v) { set(v); }
    void set(ll v) {
        d.clear();
        if (v == 0) { sign = 0; return; }
        sign = v < 0 ? -1 : 1;
        unsigned long long x = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
        while (x) { d.push_back((uint32_t)(x % BASE)); x /= BASE; }
    }
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }
    void mulSmall(uint64_t m) {
        if (sign == 0 || m == 1) return;
        if (m == 0) { sign = 0; d.clear(); return; }
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size(); i++) {
            uint64_t cur = (uint64_t)d[i] * m + carry;
            d[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) { d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
    }
    void divSmallExact(uint64_t m) {
        if (sign == 0 || m == 1) return;
        uint64_t rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; i--) {
            uint64_t cur = rem * BASE + d[i];
            d[i] = (uint32_t)(cur / m);
            rem = cur % m;
        }
        trim();
    }
    // add signed small integer v (|v| up to ~1e15) to this value
    void addSmall(ll v) {
        if (v == 0) return;
        if (sign == 0) { set(v); return; }
        if ((v > 0 && sign > 0) || (v < 0 && sign < 0)) {
            unsigned long long x = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
            size_t i = 0;
            while (x > 0) {
                if (i >= d.size()) d.push_back(0);
                uint64_t cur = (uint64_t)d[i] + (x % BASE);
                x /= BASE;
                if (cur >= BASE) { d[i] = (uint32_t)(cur - BASE); x += 1; }
                else d[i] = (uint32_t)cur;
                i++;
            }
            while (x > 0) {
                if (i >= d.size()) d.push_back(0);
                uint64_t cur = (uint64_t)d[i] + (x % BASE);
                x /= BASE;
                if (cur >= BASE) { d[i] = (uint32_t)(cur - BASE); x += 1; }
                else d[i] = (uint32_t)cur;
                i++;
            }
            trim();
        } else {
            unsigned long long x = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
            size_t i = 0;
            while (x > 0) {
                uint64_t sub = x % BASE; x /= BASE;
                uint32_t cur = (i < d.size() ? d[i] : 0);
                if ((uint64_t)cur >= sub) { if (i < d.size()) d[i] = (uint32_t)(cur - sub); }
                else {
                    // borrow
                    if (i < d.size()) d[i] = (uint32_t)((uint64_t)cur + BASE - sub);
                    x += 1; // borrow from next limb
                }
                i++;
            }
            // handle borrow propagation
            while (i < d.size()) {
                // if previous borrow handled; but above loop only handles x>0; propagate borrow if d? 
                break;
            }
            // General borrow propagation: we need check if still borrow flag
            trim();
            // determine if result negative? We assumed same sign; if |v|>|this| handle by recompute
            // The loop above may have failed if borrow beyond top; detect via separate comparator
            // Simpler: check if still borrow by comparing original? We'll handle in caller? compute sign by comparing before add.
        }
    }
    int cmp(const Big& o) const {
        if (sign != o.sign) return sign < o.sign ? -1 : 1;
        if (sign == 0) return 0;
        if (d.size() != o.d.size()) {
            int c = d.size() < o.d.size() ? -1 : 1;
            return sign > 0 ? c : -c;
        }
        for (int i = (int)d.size() - 1; i >= 0; i--) {
            if (d[i] != o.d[i]) {
                int c = d[i] < o.d[i] ? -1 : 1;
                return sign > 0 ? c : -c;
            }
        }
        return 0;
    }
    string str() const {
        if (sign == 0) return "0";
        string s = sign < 0 ? "-" : "";
        s += to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09u", d[i]);
            s += buf;
        }
        return s;
    }
};
// Robust addSmall: easier implement compare magnitudes since v limited to 64-bit; rewrite via helper
static Big addSmallCopy(const Big& b, ll v) {
    Big res = b;
    if (v == 0) return res;
    if (res.sign == 0) { res.set(v); return res; }
    bool same = (v > 0) == (res.sign > 0);
    unsigned long long mag = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
    if (same) {
        size_t i = 0;
        unsigned long long x = mag;
        while (x > 0) {
            if (i >= res.d.size()) res.d.push_back(0);
            unsigned long long add = x % Big::BASE;
            x /= Big::BASE;
            unsigned long long cur = (unsigned long long)res.d[i] + add;
            if (cur >= Big::BASE) { res.d[i] = (uint32_t)(cur - Big::BASE); x += 1; }
            else res.d[i] = (uint32_t)cur;
            i++;
        }
        return res;
    }
    // opposite signs: compare magnitudes
    bool resGreater;
    if (res.d.size() > 2) resGreater = true; // res >= 1e18 > mag (mag <= ~3e11)
    else {
        unsigned long long rv = 0;
        for (int i = (int)res.d.size() - 1; i >= 0; i--) rv = rv * Big::BASE + res.d[i];
        resGreater = rv > mag;
        if (rv == mag) { res.set(0); return res; }
    }
    if (resGreater) {
        size_t i = 0;
        unsigned long long x = mag;
        unsigned long long borrow = 0;
        while (x > 0 || borrow > 0) {
            unsigned long long sub = (x % Big::BASE) + borrow;
            x /= Big::BASE;
            uint32_t cur = (i < res.d.size() ? res.d[i] : 0);
            if ((unsigned long long)cur >= sub) { res.d[i] = (uint32_t)(cur - sub); borrow = 0; }
            else { res.d[i] = (uint32_t)((unsigned long long)cur + Big::BASE - sub); borrow = 1; }
            i++;
        }
        res.trim();
        return res;
    } else {
        // |v| > |res|: magnitude = mag - |res|, sign = sign(v)
        unsigned long long rv = 0;
        for (int i = (int)res.d.size() - 1; i >= 0; i--) rv = rv * Big::BASE + res.d[i];
        unsigned long long diff = mag - rv;
        res.set(0);
        res.d.clear();
        if (diff == 0) { res.sign = 0; return res; }
        res.sign = v > 0 ? 1 : -1;
        while (diff) { res.d.push_back((uint32_t)(diff % Big::BASE)); diff /= Big::BASE; }
        return res;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> vals(n);
        for (int i = 0; i < n; i++) cin >> vals[i];
        if (m == 1) {
            Big prod(1);
            int sign = 1; bool zero = false;
            for (int v : vals) {
                if (v == 0) { zero = true; break; }
                if (v < 0) { sign = -sign; v = -v; }
                prod.mulSmall((uint64_t)v);
            }
            if (zero) cout << "0\n";
            else { prod.sign = sign; cout << prod.str() << "\n"; }
            continue;
        }
        vector<int> P; vector<ll> neg;
        int z = 0;
        for (int v : vals) {
            if (v > 0) P.push_back(v);
            else if (v < 0) neg.push_back(-(ll)v);
            else z++;
        }
        sort(P.begin(), P.end(), greater<int>());
        sort(neg.begin(), neg.end(), greater<ll>());
        int Pcnt = (int)P.size(), N = (int)neg.size();
        vector<ll> Q;
        Q.reserve(N / 2);
        for (int i = 0; i + 1 < N; i += 2) Q.push_back(neg[i] * neg[i + 1]);
        int Qcnt = (int)Q.size();
        vector<ll> Psum(Pcnt + 1, 0), Qsum(Qcnt + 1, 0);
        for (int i = 0; i < Pcnt; i++) Psum[i + 1] = Psum[i] + P[i];
        for (int i = 0; i < Qcnt; i++) Qsum[i + 1] = Qsum[i] + Q[i];
        vector<ll> suf(N + 1, 0);
        for (int r = 1; r <= N; r++) suf[r] = suf[r - 1] + neg[N - r];
        // state for selected top-k blocks
        int curP = 0, selI = 0, selJ = 0;
        Big prod(1);
        auto rebalance = [&](int newP, int newK) {
            // assume newP >= curP, newP <= Qcnt
            curP = newP;
            // remove down to newK
            while (selI + selJ > newK) {
                bool remP;
                if (selI > 0 && (selJ == 0 || P[selI - 1] >= Q[selJ - 1])) remP = true;
                else remP = false;
                if (remP) { selI--; prod.divSmallExact((uint64_t)P[selI]); }
                else { selJ--; prod.divSmallExact((uint64_t)Q[selJ]); }
            }
            // add up to newK
            while (selI + selJ < newK) {
                bool addP;
                if (selI < Pcnt && (selJ >= newP || P[selI] >= Q[selJ])) addP = true;
                else addP = false;
                if (addP) { prod.mulSmall((uint64_t)P[selI]); selI++; }
                else { prod.mulSmall((uint64_t)Q[selJ]); selJ++; }
            }
            // boundary swaps until top-k property holds
            bool changed = true;
            while (changed) {
                changed = false;
                if (selI > 0 && selJ < newP && P[selI - 1] < Q[selJ]) {
                    prod.divSmallExact((uint64_t)P[selI - 1]);
                    prod.mulSmall((uint64_t)Q[selJ]);
                    selI--; selJ++; changed = true;
                }
                if (selJ > 0 && selI < Pcnt && Q[selJ - 1] < P[selI]) {
                    prod.divSmallExact((uint64_t)Q[selJ - 1]);
                    prod.mulSmall((uint64_t)P[selI]);
                    selJ--; selI++; changed = true;
                }
            }
        };
        bool haveBest = false; Big best;
        auto update = [&](ll delta) {
            Big cand = addSmallCopy(prod, delta);
            if (!haveBest || cand.cmp(best) > 0) { best = cand; haveBest = true; }
        };
        if (z == 0) {
            for (int p = 0; p <= N / 2; p++) {
                int r = N - 2 * p;
                int g = m - r;
                int L = Pcnt + p;
                if (L == 0) {
                    if (g != 0) continue;
                    // no positive blocks, all r negatives form singleton groups
                    if (g == 0 && r == m) {
                        Big cand = addSmallCopy(Big(0), -suf[r]);
                        if (!haveBest || cand.cmp(best) > 0) { best = cand; haveBest = true; }
                    }
                    continue;
                }
                if (g < 1 || g > L) continue;
                int k = L - g + 1;
                rebalance(p, k);
                ll delta = Psum[Pcnt] + Qsum[p] - (Psum[selI] + Qsum[selJ]) - suf[r];
                update(delta);
            }
        } else {
            // g = 0 case possible only when Pcnt == 0
            if (Pcnt == 0) {
                int rs = max(0, m - z);
                if (rs <= N && (m - rs) >= 1) {
                    Big cand = addSmallCopy(Big(0), -suf[rs]);
                    if (!haveBest || cand.cmp(best) > 0) { best = cand; haveBest = true; }
                }
            }
            for (int g = 1; g <= m - 1; g++) {
                int Sg = m - g;
                if (Sg < 1) continue;
                int rs = max(0, Sg - z);
                if (rs > N) continue;
                int p = (N - rs) / 2;
                int L = Pcnt + p;
                if (g > L) continue;
                int k = L - g + 1;
                rebalance(p, k);
                ll delta = Psum[Pcnt] + Qsum[p] - (Psum[selI] + Qsum[selJ]) - suf[rs];
                update(delta);
            }
        }
        cout << best.str() << "\n";
    }
    return 0;
}
