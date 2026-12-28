#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int bufpos = 0, buflen = 0;
static inline int readc() {
    if (bufpos >= buflen) {
        buflen = (int)fread(buf, 1, BUFSIZE, stdin);
        bufpos = 0;
        if (buflen <= 0) return -1;
    }
    return buf[bufpos++];
}
static inline bool readUInt(unsigned long long &out) {
    int c;
    do { c = readc(); if (c == -1) return false; } while (c < '0' || c > '9');
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned long long)(c - '0');
        c = readc();
    }
    out = x;
    return true;
}
int main() {
    unsigned long long Nn, Ll, Uu;
    while (readUInt(Nn)) {
        if (!readUInt(Ll)) break;
        if (!readUInt(Uu)) break;
        int N = (int)Nn, L = (int)Ll, U = (int)Uu;
        vector<unsigned int> a(N);
        for (int i = 0; i < N; ++i) {
            unsigned long long x;
            readUInt(x);
            a[i] = (unsigned int)x;
        }
        vector<unsigned int> vals(a);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int M = (int)vals.size();
        vector<int> rk(N);
        for (int i = 0; i < N; ++i) {
            rk[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
        }
        vector<int> freqU(M, 0), freqL(M, 0);
        int lo = 0, hi = 0;
        int distU = 0, distL = 0;
        long long ans = 0;
        for (int r = 0; r < N; ++r) {
            int id = rk[r];
            if (freqU[id]++ == 0) ++distU;
            if (freqL[id]++ == 0) ++distL;
            while (distU > U) {
                int x = rk[lo++];
                if (--freqU[x] == 0) --distU;
            }
            while (hi <= r) {
                int x = rk[hi];
                if (freqL[x] > 1) {
                    --freqL[x];
                    ++hi;
                } else if (distL > L) {
                    --freqL[x];
                    --distL;
                    ++hi;
                } else break;
            }
            if (distL >= L) {
                int hiValid = hi;
                if (hiValid >= lo) ans += (long long)(hiValid - lo + 1);
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
