#include <bits/stdc++.h>
using namespace std;

// Fast input reader based on fread buffering.
namespace fastio {

static const int BUFSZ = 1 << 16;
static char buf[BUFSZ];
static int bufPos = 0;
static int bufLen = 0;

static inline int getChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, BUFSZ, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return (unsigned char)buf[bufPos++];
}

// Reads a signed integer into out. Returns false on end of input.
template <class T>
static bool readInt(T &out) {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = getChar();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = getChar();
    }
    T x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (T)(c - '0');
        c = getChar();
    }
    out = neg ? -x : x;
    return true;
}

}  // namespace fastio

int main() {
    long long T = 0;
    if (!fastio::readInt<long long>(T)) return 0;

    string out;
    out.reserve((size_t)max<long long>(1, T) * 24);

    char tmp[32];

    for (long long tc = 0; tc < T; ++tc) {
        long long n = 0;
        if (!fastio::readInt<long long>(n)) break;
        if (n < 0) n = 0;

        vector<long long> a((size_t)n);
        vector<long long> b((size_t)n);

        for (long long i = 0; i < n; ++i) {
            long long v = 0;
            fastio::readInt<long long>(v);
            a[(size_t)i] = v;
        }
        for (long long i = 0; i < n; ++i) {
            long long v = 0;
            fastio::readInt<long long>(v);
            b[(size_t)i] = v;
        }

        // Rearrangement inequality: minimum dot product is obtained by
        // pairing the smallest of one sequence with the largest of the other.
        sort(a.begin(), a.end());
        sort(b.begin(), b.end(), greater<long long>());

        long long sum = 0;
        for (long long i = 0; i < n; ++i) {
            sum += a[(size_t)i] * b[(size_t)i];
        }

        // Convert sum to decimal text.
        int len = 0;
        if (sum == 0) {
            tmp[len++] = '0';
        } else {
            bool neg = false;
            unsigned long long u;
            if (sum < 0) {
                neg = true;
                u = (unsigned long long)(-(sum + 1)) + 1ULL;
            } else {
                u = (unsigned long long)sum;
            }
            char rev[32];
            int rl = 0;
            while (u > 0) {
                rev[rl++] = (char)('0' + (int)(u % 10ULL));
                u /= 10ULL;
            }
            if (neg) tmp[len++] = '-';
            while (rl > 0) tmp[len++] = rev[--rl];
        }
        out.append(tmp, (size_t)len);
        out.push_back('\n');
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
