#include <bits/stdc++.h>
using namespace std;

static const int BUF_SIZE = 1 << 20;
static char inbuf[BUF_SIZE];
static int inPos = 0, inLen = 0;
inline int readChar() {
    if (inPos >= inLen) {
        inLen = (int)fread(inbuf, 1, BUF_SIZE, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inbuf[inPos++];
}
inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    vector<int> q(T);
    int maxQ = 5;
    for (int i = 0; i < T; ++i) {
        q[i] = readInt();
        if (q[i] > maxQ) maxQ = q[i];
    }
    static const int res[8] = {1, 7, 11, 13, 17, 19, 23, 29};
    int remIdx[30];
    for (int i = 0; i < 30; ++i) remIdx[i] = -1;
    for (int i = 0; i < 8; ++i) remIdx[res[i]] = i;

    int maxBlock = maxQ / 30;
    size_t numBits = (size_t)(maxBlock + 1) * 8 + 8;
    size_t numWords = (numBits + 63) / 64;
    vector<unsigned long long> bits(numWords, ~0ULL);
    // mark 1 as non-prime: block 0, residue 1 -> bit 0
    bits[0] &= ~1ULL;
    // clear unused tail bits beyond numBits
    if (numBits & 63) {
        bits[numWords - 1] &= ((1ULL << (numBits & 63)) - 1);
    }
    int limit = (int)sqrt((double)maxQ);
    while ((long long)(limit + 1) * (limit + 1) <= maxQ) ++limit;
    while ((long long)limit * limit > maxQ) --limit;
    for (int p = 7; p <= limit; p += 2) {
        int rp = p % 30;
        int jp = remIdx[rp];
        if (jp < 0) continue;
        long long pidx = (long long)(p / 30) * 8 + jp;
        if (((bits[pidx >> 6] >> (pidx & 63)) & 1ULL) == 0) continue; // composite
        for (int j = 0; j < 8; ++j) {
            int rk = res[j];
            int diff = rk - rp;
            if (diff < 0) diff += 30;
            long long k = (long long)p + diff;
            long long m = (long long)p * k;
            if (m > maxQ) continue;
            int rm = (int)(m % 30);
            int off = remIdx[rm];
            long long block = m / 30;
            for (long long b = block; b <= maxBlock; b += p) {
                long long idx = b * 8 + off;
                bits[idx >> 6] &= ~(1ULL << (idx & 63));
            }
        }
    }
    vector<int> pref(numWords + 1, 0);
    for (size_t i = 0; i < numWords; ++i) {
        pref[i + 1] = pref[i] + __builtin_popcountll(bits[i]);
    }
    string out;
    out.reserve((size_t)T * 12);
    for (int i = 0; i < T; ++i) {
        int n = q[i];
        if (n == 2) { out += "1 1\n"; continue; }
        if (n == 3) { out += "2 1\n"; continue; }
        if (n == 5) { out += "2 2\n"; continue; }
        if (n < 7) { out += "-1\n"; continue; }
        int r = n % 30;
        int off = remIdx[r];
        if (off < 0) { out += "-1\n"; continue; }
        size_t idx = (size_t)(n / 30) * 8 + off;
        size_t w = idx >> 6;
        int bpos = (int)(idx & 63);
        unsigned long long mask = (bpos == 63) ? ~0ULL : ((1ULL << (bpos + 1)) - 1);
        if (((bits[w] & mask) >> bpos & 1ULL) == 0) {
            out += "-1\n";
            continue;
        }
        long long k = 3LL + pref[w] + __builtin_popcountll(bits[w] & mask);
        long long row = (long long)((sqrt(1.0 + 8.0 * (double)k) - 1.0) / 2.0);
        while (row * (row + 1) / 2 < k) ++row;
        while (row > 1 && (row - 1) * row / 2 >= k) --row;
        long long col = k - row * (row - 1) / 2;
        out += to_string(row);
        out.push_back(' ');
        out += to_string(col);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
