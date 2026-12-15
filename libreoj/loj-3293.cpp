#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx = 0, size = 0;
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template<class T>
    bool readInt(T &out) {
        char c;
        do { c = getChar(); if (!c) return false; } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = getChar(); }
        T val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getChar(); }
        out = neg ? -val : val;
        return true;
    }
};

int main() {
    FastScanner fs;
    int N; ll L;
    if (!fs.readInt(N)) return 0;
    fs.readInt(L);
    // Squared distance to station i on the highway:
    //   f_i(t) = (t - x_i)^2 + y_i^2 = t^2 + (-2 x_i) t + (x_i^2 + y_i^2)
    // The answer is sqrt(max_{t in [0,L]} min_i f_i(t)).
    // t^2 is common, so we only need the lower envelope of lines
    // m_i t + b_i with slopes m_i = -2 x_i (strictly decreasing since x is sorted).
    vector<ll> hm, hb, hsnum, hsden;
    hm.reserve(N); hb.reserve(N); hsnum.reserve(N); hsden.reserve(N);
    for (int i = 0; i < N; i++) {
        ll x, y;
        fs.readInt(x); fs.readInt(y);
        ll m = -2 * x;
        ll b = x * x + y * y;
        if (!hm.empty() && hm.back() == m) {
            if (hb.back() <= b) continue;
            hm.pop_back(); hb.pop_back(); hsnum.pop_back(); hsden.pop_back();
        }
        if (hm.empty()) {
            hm.push_back(m); hb.push_back(b);
            hsnum.push_back(0); hsden.push_back(1); // start = -infinity (dummy)
            continue;
        }
        while (true) {
            ll num = b - hb.back();
            ll den = hm.back() - m; // > 0
            if (hm.size() == 1) {
                hm.push_back(m); hb.push_back(b);
                hsnum.push_back(num); hsden.push_back(den);
                break;
            }
            // new intersection <= start of last line => last line is useless
            if ((lll)num * hsden.back() <= (lll)hsnum.back() * den) {
                hm.pop_back(); hb.pop_back(); hsnum.pop_back(); hsden.pop_back();
            } else {
                hm.push_back(m); hb.push_back(b);
                hsnum.push_back(num); hsden.push_back(den);
                break;
            }
        }
    }
    int hsz = (int)hm.size();
    long double best = -1.0L;
    // Active line at t = 0
    int j0 = 0;
    while (j0 + 1 < hsz && hsnum[j0 + 1] <= 0) j0++;
    {
        lll v = (lll)hb[j0];
        long double vd = (long double)v;
        if (vd > best) best = vd;
    }
    // Active line at t = L
    int jL = 0;
    while (jL + 1 < hsz && (lll)hsnum[jL + 1] <= (lll)L * hsden[jL + 1]) jL++;
    {
        lll v = (lll)L * L + (lll)hm[jL] * L + hb[jL];
        long double vd = (long double)v;
        if (vd > best) best = vd;
    }
    // Breakpoints inside [0, L]
    for (int j = 1; j < hsz; j++) {
        ll num = hsnum[j], den = hsden[j];
        if (num < 0) continue;
        if ((lll)num > (lll)L * den) break;
        lll numer = (lll)num * num + (lll)hm[j] * num * den + (lll)hb[j] * den * den;
        long double v = (long double)numer / ((long double)den * (long double)den);
        if (v > best) best = v;
    }
    if (best < 0) best = 0;
    printf("%.6Lf\n", sqrtl(best));
    return 0;
}
// Time: O(N), Memory: O(N)
