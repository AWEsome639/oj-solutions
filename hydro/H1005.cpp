#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

class FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx, size;
public:
    FastInput() : idx(0), size(0) {}
    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    bool nextLongLong(long long &out) {
        char c = read();
        while (c && c != '-' && (c < '0' || c > '9')) c = read();
        if (!c) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = read(); }
        long long v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = read(); }
        out = neg ? -v : v;
        return true;
    }
};

int main() {
    FastInput in;
    long long tn, tp, tm;
    if (!in.nextLongLong(tn)) return 0;
    in.nextLongLong(tp);
    in.nextLongLong(tm);
    int n = (int)tn, p = (int)tp, m = (int)tm;

    vector<int> A((size_t)n * p), B((size_t)p * m);
    long long x;
    for (size_t i = 0; i < A.size(); ++i) {
        in.nextLongLong(x);
        x %= MOD;
        if (x < 0) x += MOD;
        A[i] = (int)x;
    }
    for (size_t i = 0; i < B.size(); ++i) {
        in.nextLongLong(x);
        x %= MOD;
        if (x < 0) x += MOD;
        B[i] = (int)x;
    }

    vector<int> C((size_t)n * m);
    vector<unsigned long long> acc(m);
    for (int i = 0; i < n; ++i) {
        fill(acc.begin(), acc.end(), 0ULL);
        const int *arow = &A[(size_t)i * p];
        for (int k = 0; k < p; ++k) {
            unsigned long long aik = (unsigned long long)arow[k];
            if (aik != 0) {
                const int *brow = &B[(size_t)k * m];
                for (int j = 0; j < m; ++j) acc[j] += aik * (unsigned long long)brow[j];
            }
            // Unconditional periodic reduction: at most 8 products per slot.
            if ((k & 7) == 7) {
                for (int j = 0; j < m; ++j) acc[j] %= (unsigned long long)MOD;
            }
        }
        int *crow = &C[(size_t)i * m];
        for (int j = 0; j < m; ++j) crow[j] = (int)(acc[j] % (unsigned long long)MOD);
    }

    string out;
    out.reserve((size_t)n * m * 3 + 1024);
    for (int i = 0; i < n; ++i) {
        const int *crow = &C[(size_t)i * m];
        for (int j = 0; j < m; ++j) {
            if (j > 0) out.push_back(' ');
            out += to_string(crow[j]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
