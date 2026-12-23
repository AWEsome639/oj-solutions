#include <bits/stdc++.h>
using namespace std;

static char outbuf[1 << 16];
static int outlen = 0;

static inline void flushOut() {
    if (outlen > 0) {
        fwrite(outbuf, 1, outlen, stdout);
        outlen = 0;
    }
}

static inline void putChar(char c) {
    if (outlen == (1 << 16)) flushOut();
    outbuf[outlen++] = c;
}

static inline void writeInt(int x) {
    char s[12];
    int n = 0;
    do {
        s[n++] = char('0' + x % 10);
        x /= 10;
    } while (x > 0);
    while (n > 0) putChar(s[--n]);
    putChar('\n');
}

static char inbuf[1 << 16];
static int inpos = 0, inlen = 0;

static inline int getChar() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return EOF;
    }
    return inbuf[inpos++];
}

static inline bool readInt(int &x) {
    int c = getChar();
    while (c != EOF && (c < '0' || c > '9')) c = getChar();
    if (c == EOF) return false;
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    return true;
}

int main() {
    const int LIM = 46340;

    vector<bool> baseComp(LIM + 1, false);
    vector<int> primes;
    primes.reserve(5000);

    for (int i = 2; i <= LIM; ++i) {
        if (!baseComp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM) {
                for (long long j = 1LL * i * i; j <= LIM; j += i) {
                    baseComp[(int)j] = true;
                }
            }
        }
    }

    static vector<char> comp(500005);

    int t;
    if (!readInt(t)) return 0;

    while (t--) {
        int L, U;
        readInt(L);
        readInt(U);

        if (L == 2) writeInt(2);

        long long lo = (L % 2 == 0) ? (long long)L + 1 : (long long)L;
        if (lo < 3) lo = 3;

        if (lo <= U) {
            int len = (int)((U - lo) / 2) + 1;
            fill(comp.begin(), comp.begin() + len, 0);

            for (size_t k = 0; k < primes.size(); ++k) {
                int p = primes[k];
                if (p == 2) continue;

                long long pp = 1LL * p * p;
                if (pp > U) break;

                long long start = ((long long)L + p - 1) / p * p;
                if (start < pp) start = pp;
                if ((start & 1LL) == 0) start += p;
                if (start > U) continue;

                int idx = (int)((start - lo) >> 1);
                while (idx < len) {
                    comp[idx] = 1;
                    idx += p;
                }
            }

            for (int i = 0; i < len; ++i) {
                if (!comp[i]) {
                    writeInt((int)(lo + 2LL * i));
                }
            }
        }
    }

    flushOut();
    return 0;
}
