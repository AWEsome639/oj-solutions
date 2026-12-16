#include <bits/stdc++.h>
using namespace std;

static const int DEG = 10000;             // units per degree (4 decimals)
static const long long L = 360LL * DEG;   // 360 degrees in scaled units

struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;
    FastIn() : pos(0), len(0) {}
    inline char get() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        return buf[pos++];
    }
    // read a decimal token and return value * 10000 (truncating after 4 decimals)
    inline int readCoord() {
        char c;
        do { c = get(); } while (c && c <= ' ');
        int sign = 1;
        if (c == '-') { sign = -1; c = get(); }
        else if (c == '+') { c = get(); }
        long long whole = 0;
        while (c >= '0' && c <= '9') { whole = whole * 10 + (c - '0'); c = get(); }
        long long frac = 0;
        int fd = 0;
        if (c == '.') {
            c = get();
            while (c >= '0' && c <= '9') {
                if (fd < 4) { frac = frac * 10 + (c - '0'); ++fd; }
                c = get();
            }
        }
        while (fd < 4) { frac *= 10; ++fd; }
        long long v = whole * DEG + frac;
        return (int)(sign * v);
    }
    inline int readInt() {
        char c;
        do { c = get(); } while (c && c <= ' ');
        int sign = 1;
        if (c == '-') { sign = -1; c = get(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = get(); }
        return sign * x;
    }
};

static inline long long normMod(long long x) {
    x %= L;
    if (x < 0) x += L;
    return x;
}

int main() {
    FastIn in;
    int n = in.readInt();
    if (n <= 0) return 0;
    vector<pair<int, int> > p1(n), p2(n);
    for (int i = 0; i < n; ++i) {
        int a = in.readCoord();
        int b = in.readCoord();
        p1[i] = make_pair(a, b);
    }
    for (int i = 0; i < n; ++i) {
        int a = in.readCoord();
        int b = in.readCoord();
        p2[i] = make_pair(a, b);
    }
    sort(p1.begin(), p1.end());
    sort(p2.begin(), p2.end());

    // group both maps by latitude and compare group positions
    vector<pair<int, int> > g1, g2; // [start, end) in sorted arrays
    {
        int i = 0;
        while (i < n) {
            int j = i;
            while (j < n && p1[j].first == p1[i].first) ++j;
            g1.push_back(make_pair(i, j));
            i = j;
        }
    }
    {
        int i = 0;
        while (i < n) {
            int j = i;
            while (j < n && p2[j].first == p2[i].first) ++j;
            g2.push_back(make_pair(i, j));
            i = j;
        }
    }
    if (g1.size() != g2.size()) { puts("Different"); return 0; }
    int G = (int)g1.size();
    for (int k = 0; k < G; ++k) {
        if (p1[g1[k].first].first != p2[g2[k].first].first) { puts("Different"); return 0; }
        if (g1[k].second - g1[k].first != g2[k].second - g2[k].first) { puts("Different"); return 0; }
    }

    vector<long long> deltas;
    deltas.reserve(n);
    vector<long long> A, B, dA, dB;
    vector<int> pi;
    for (int k = 0; k < G; ++k) {
        int s1 = g1[k].first, e1 = g1[k].second;
        int s2 = g2[k].first, e2 = g2[k].second;
        int s = e1 - s1;
        if (s == 1) {
            long long a0 = normMod((long long)p1[s1].second);
            long long b0 = normMod((long long)p2[s2].second);
            deltas.push_back(normMod(b0 - a0));
            continue;
        }
        A.resize(s); B.resize(s); dA.resize(s); dB.resize(s);
        for (int i = 0; i < s; ++i) {
            A[i] = (long long)p1[s1 + i].second;
            B[i] = (long long)p2[s2 + i].second;
        }
        // points in a group are sorted by (lat, lon); with lat fixed, signed lon is
        // ascending, which is one cyclic traversal of the longitudes around the axis.
        for (int i = 0; i + 1 < s; ++i) {
            dA[i] = normMod(A[i + 1] - A[i]);
            dB[i] = normMod(B[i + 1] - B[i]);
        }
        dA[s - 1] = normMod(A[0] - A[s - 1]);
        dB[s - 1] = normMod(B[0] - B[s - 1]);

        // KMP prefix function on dA
        pi.assign(s, 0);
        for (int i = 1; i < s; ++i) {
            int j = pi[i - 1];
            while (j > 0 && dA[i] != dA[j]) j = pi[j - 1];
            if (dA[i] == dA[j]) ++j;
            pi[i] = j;
        }
        // scan text dB repeated twice (length 2s-1), record matches starting at j < s
        int j = 0;
        for (int t = 0; t < 2 * s - 1; ++t) {
            long long c = dB[t % s];
            while (j > 0 && c != dA[j]) j = pi[j - 1];
            if (c == dA[j]) ++j;
            if (j == s) {
                int start = t - s + 1;
                if (start < s) {
                    deltas.push_back(normMod(B[start] - A[0]));
                }
                j = pi[j - 1];
            }
        }
    }
    if ((int)deltas.size() < G) { puts("Different"); return 0; }
    sort(deltas.begin(), deltas.end());
    for (size_t i = 0; i + G - 1 < deltas.size(); ) {
        size_t j = i;
        while (j < deltas.size() && deltas[j] == deltas[i]) ++j;
        if ((int)(j - i) >= G) { puts("Same"); return 0; }
        i = j;
    }
    puts("Different");
    return 0;
}
// Time: O(n log n) (sort + per-latitude cyclic gap KMP + vote over rotation deltas), Memory: O(n)
