#include <bits/stdc++.h>
using namespace std;
static const uint32_t primes[5] = {2, 3, 5, 7, 11};
struct VecBig {
    vector<uint32_t> w; // little endian base 2^32
    VecBig() : w(1, 1u) {}
    void mulSmall(uint32_t m) {
        uint64_t carry = 0;
        for (size_t i = 0; i < w.size(); ++i) {
            uint64_t cur = (uint64_t)w[i] * m + carry;
            w[i] = (uint32_t)cur;
            carry = cur >> 32;
        }
        while (carry) { w.push_back((uint32_t)carry); carry >>= 32; }
    }
    void mulU64(uint64_t m) {
        unsigned __int128 carry = 0;
        for (size_t i = 0; i < w.size(); ++i) {
            unsigned __int128 cur = (unsigned __int128)w[i] * m + carry;
            w[i] = (uint32_t)cur;
            carry = cur >> 32;
        }
        while (carry) { w.push_back((uint32_t)carry); carry >>= 32; }
    }
    int bitlen() const {
        int i = (int)w.size() - 1;
        while (i > 0 && w[i] == 0) --i;
        uint32_t top = w[i];
        int b = 0;
        while (top) { ++b; top >>= 1; }
        return i * 32 + b;
    }
    int getBit(int pos) const {
        int limb = pos >> 5, off = pos & 31;
        if (limb >= (int)w.size()) return 0;
        return (w[limb] >> off) & 1u;
    }
};
static double exactScaledDouble(const VecBig &Q) {
    int bl = Q.bitlen();
    int E = bl - 1 - 1074;
    int t = bl - 53;
    if (t <= 0) {
        // not expected here, but handle small values
        unsigned long long a = Q.w[0];
        return ldexp((double)a, E - 52);
    }
    uint64_t a = 0;
    for (int pos = bl - 1; pos >= t; --pos) a = (a << 1) | (uint64_t)Q.getBit(pos);
    int half = Q.getBit(t - 1);
    bool lower = false;
    for (int pos = 0; pos <= t - 2; ++pos) if (Q.getBit(pos)) { lower = true; break; }
    if (half && (lower || (a & 1ULL))) ++a;
    if (a == (1ULL << 53)) { a >>= 1; ++E; }
    return ldexp((double)a, E - 52);
}
static bool check(double m0, int m1, const unsigned char *target) {
    double x = m0;
    for (int old = m1; old >= 1; --old) x /= (double)primes[old % 5];
    unsigned char out[8];
    memcpy(out, &x, 8);
    for (int i = 0; i < 8; ++i) if (out[i] != target[i]) return false;
    return true;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char inbuf[32];
    for (int tc = 0; tc < T; ++tc) {
        scanf("%s", inbuf);
        string s = inbuf;
        unsigned char target[8] = {0};
        for (int i = 0; i < (int)s.size() && i < 6; ++i) target[i] = (unsigned char)s[i];
        uint64_t M = 0;
        for (int i = 0; i < 8; ++i) M |= ((uint64_t)target[i]) << (8 * i);
        bool done = false;
        for (int m1 = 494; m1 <= 500 && !done; ++m1) {
            VecBig Q;
            for (int old = 1; old <= m1; ++old) Q.mulSmall(primes[old % 5]);
            Q.mulU64(M);
            double cand = exactScaledDouble(Q);
            for (int d = 0; d <= 30 && !done; ++d) {
                for (int sg = 0; sg < (d == 0 ? 1 : 2) && !done; ++sg) {
                    double x = cand;
                    for (int r = 0; r < d; ++r) x = nextafter(x, sg == 0 ? -INFINITY : INFINITY);
                    if (check(x, m1, target)) {
                        char buf[64];
                        snprintf(buf, sizeof(buf), "%.17g", x);
                        string num = buf;
                        if (num.find('.') == string::npos && num.find('e') == string::npos && num.find('E') == string::npos) num += ".0";
                        out += num + " " + to_string(m1) + "\n";
                        done = true;
                    }
                }
            }
        }
        if (!done) out += "0 0\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
