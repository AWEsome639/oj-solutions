#include <bits/stdc++.h>
using namespace std;

/* Fast input: buffer based reader, avoids cin overhead at 1e6 ops. */
static const int BUF_SIZE = 1 << 20;
static char inbuf[BUF_SIZE];
static int inpos = 0, inlen = 0;

static inline char gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUF_SIZE, stdin);
        inpos = 0;
        if (inlen <= 0) return 0;
    }
    return inbuf[inpos++];
}

static inline bool readInt(long long &x) {
    char c = gc();
    while (c != 0 && (c < '0' || c > '9')) c = gc();
    if (c == 0) return false;
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return true;
}

/* Fast output: manual buffer, one fwrite per flush. */
static const int OUT_SIZE = 1 << 22;
static char outbuf[OUT_SIZE];
static int outlen = 0;

static inline void outPut(const char *s, int len) {
    if (outlen + len > OUT_SIZE) {
        fwrite(outbuf, 1, outlen, stdout);
        outlen = 0;
    }
    memcpy(outbuf + outlen, s, len);
    outlen += len;
}

int main() {
    long long nn = 0, mm = 0;
    if (!readInt(nn)) return 0;
    readInt(mm);
    int n = (int)nn, m = (int)mm;

    vector<unsigned char> opType(m); /* 1 = update, 0 = query */
    vector<int> opA(m), opB(m);
    vector<int> vals;
    vals.reserve((size_t)2 * m + 1);
    vals.push_back(0); /* initial values are all zero */

    for (int i = 0; i < m; i++) {
        char c = gc();
        while (c != 0 && c != 'U' && c != 'Z') c = gc();
        long long x = 0, y = 0;
        readInt(x);
        readInt(y);
        opType[i] = (c == 'U') ? 1 : 0;
        opA[i] = (int)x;
        opB[i] = (int)y;
        vals.push_back((int)y); /* U: new value a, Z: target s */
    }

    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();

    /* Fenwick trees over compressed values: count of items and their sum. */
    vector<int> cnt(K + 1, 0);
    vector<long long> sm(K + 1, 0);
    vector<int> cur(n + 1, 0);

    /* All n elements start at value 0. Build the trees in O(K). */
    int zeroRank = (int)(lower_bound(vals.begin(), vals.end(), 0) - vals.begin()) + 1;
    cnt[zeroRank] = n;
    for (int i = 1; i <= K; i++) {
        int j = i + (i & (-i));
        if (j <= K) {
            cnt[j] += cnt[i];
            sm[j] += sm[i];
        }
    }

    for (int i = 0; i < m; i++) {
        if (opType[i]) {
            int k = opA[i];
            int a = opB[i];
            int old = cur[k];
            if (old != a) {
                int r1 = (int)(lower_bound(vals.begin(), vals.end(), old) - vals.begin()) + 1;
                for (int p = r1; p <= K; p += p & (-p)) {
                    cnt[p] -= 1;
                    sm[p] -= old;
                }
                int r2 = (int)(lower_bound(vals.begin(), vals.end(), a) - vals.begin()) + 1;
                for (int p = r2; p <= K; p += p & (-p)) {
                    cnt[p] += 1;
                    sm[p] += a;
                }
                cur[k] = a;
            }
        } else {
            int c = opA[i];
            long long s = (long long)opB[i];
            /* idx = number of compressed values strictly smaller than s. */
            int idx = (int)(lower_bound(vals.begin(), vals.end(), (int)s) - vals.begin());
            int pc = 0;
            long long ps = 0;
            for (int p = idx; p > 0; p -= p & (-p)) {
                pc += cnt[p];
                ps += sm[p];
            }
            /* sum of min(a_i, s) = (sum of a_i < s) + s * (count of a_i >= s) */
            long long total = ps + s * (long long)(n - pc);
            /* Feasible iff total capacity >= c * s. */
            if (total >= (long long)c * s) outPut("TAK\n", 4);
            else outPut("NIE\n", 4);
        }
    }

    if (outlen > 0) fwrite(outbuf, 1, outlen, stdout);
    return 0;
}
