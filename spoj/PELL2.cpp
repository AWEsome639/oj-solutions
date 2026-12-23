#include <bits/stdc++.h>
using namespace std;
struct Big {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> d;
    Big(uint64_t x = 0) {
        while (x) { d.push_back((uint32_t)(x % BASE)); x /= BASE; }
    }
    void mul(uint32_t a) {
        if (a == 0) { d.clear(); return; }
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t cur = (uint64_t)d[i] * a + carry;
            d[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) { d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
    }
    void add(const Big &b) {
        size_t n = max(d.size(), b.d.size());
        d.resize(n, 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t s = (uint64_t)d[i] + (i < b.d.size() ? b.d[i] : 0) + carry;
            if (s >= BASE) { d[i] = (uint32_t)(s - BASE); carry = 1; }
            else { d[i] = (uint32_t)s; carry = 0; }
        }
        if (carry) d.push_back((uint32_t)carry);
    }
    string str() const {
        if (d.empty()) return "0";
        string s = to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            uint32_t v = d[i];
            snprintf(buf, sizeof(buf), "%09u", v);
            s += buf;
        }
        return s;
    }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int D;
        scanf("%d", &D);
        int a0 = (int)std::sqrt((double)D);
        while ((long long)(a0 + 1) * (a0 + 1) <= D) ++a0;
        while ((long long)a0 * a0 > D) --a0;
        if ((long long)a0 * a0 == D) {
            out += "-1\n";
            continue;
        }
        vector<int> per;
        long long m = 0, d = 1, a = a0;
        do {
            m = d * a - m;
            d = (D - m * m) / d;
            a = (a0 + m) / d;
            per.push_back((int)a);
        } while (a != 2LL * a0);
        int L = (int)per.size();
        long long idx = (L % 2 == 0) ? (long long)(L - 1) : (long long)(2 * L - 1);
        Big pm2(0), pm1(1), qm2(1), qm1(0);
        for (long long i = 0; i <= idx; ++i) {
            uint32_t ai = (i == 0) ? (uint32_t)a0 : (uint32_t)per[(size_t)((i - 1) % L)];
            Big np = pm1; np.mul(ai); np.add(pm2);
            Big nq = qm1; nq.mul(ai); nq.add(qm2);
            pm2 = pm1; pm1 = np;
            qm2 = qm1; qm1 = nq;
        }
        out += pm1.str();
        out.push_back(' ');
        out += qm1.str();
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
