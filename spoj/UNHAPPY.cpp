#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int MAXL = 19;
static const int MAXS = 81 * 19;
static int digitSqSum(int x) {
    int s = 0;
    while (x > 0) { int d = x % 10; s += d * d; x /= 10; }
    return s;
}
int main() {
    // happiness classification for possible digit-square sums
    vector<char> happy(MAXS + 1, 0);
    for (int s = 1; s <= MAXS; ++s) {
        int cur = s;
        vector<int> seen;
        bool isH = false;
        for (int steps = 0; steps < 1000; ++steps) {
            if (cur == 1) { isH = true; break; }
            if (cur == 0) { isH = false; break; }
            bool repeated = false;
            for (int v : seen) if (v == cur) { repeated = true; break; }
            if (repeated) { isH = false; break; }
            seen.push_back(cur);
            cur = digitSqSum(cur);
        }
        happy[s] = isH ? 1 : 0;
    }
    // cnt[len][sum] = number of len-digit strings with square sum = sum
    static ull cnt[MAXL + 1][MAXS + 1];
    cnt[0][0] = 1;
    for (int len = 1; len <= MAXL; ++len) {
        int maxPrev = 81 * (len - 1);
        for (int s = 0; s <= maxPrev; ++s) {
            if (!cnt[len - 1][s]) continue;
            for (int d = 0; d <= 9; ++d) cnt[len][s + d * d] += cnt[len - 1][s];
        }
    }
    // good[len][base] = count of len-digit suffixes whose square sum + base is happy
    static ull good[MAXL + 1][MAXS + 1];
    for (int len = 0; len <= MAXL; ++len) {
        int maxSuf = 81 * len;
        for (int base = 0; base <= MAXS; ++base) {
            ull sum = 0;
            int lim = min(maxSuf, MAXS - base);
            for (int ss = 0; ss <= lim; ++ss) {
                if (happy[base + ss]) sum += cnt[len][ss];
            }
            good[len][base] = sum;
        }
    }
    auto happyUpto = [&](ull X) -> ull {
        if (X == 0) return 0;
        string s = to_string(X);
        int L = (int)s.size();
        ull res = 0;
        int pref = 0;
        for (int pos = 0; pos < L; ++pos) {
            int cur = s[pos] - '0';
            int rem = L - pos - 1;
            for (int d = 0; d < cur; ++d) {
                int base = pref + d * d;
                if (base <= MAXS) res += good[rem][base];
            }
            pref += cur * cur;
        }
        if (pref <= MAXS && happy[pref]) ++res;
        return res;
    };
    ull lo, hi;
    string out;
    while (scanf("%llu %llu", &lo, &hi) == 2) {
        if (lo == 0 && hi == 0) break;
        ull happyHi = happyUpto(hi);
        ull happyLo = (lo > 0) ? happyUpto(lo - 1) : 0;
        ull unhappyHi = hi - happyHi;
        ull unhappyLo = (lo > 0) ? ((lo - 1) - happyLo) : 0;
        ull ans = unhappyHi - unhappyLo;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
