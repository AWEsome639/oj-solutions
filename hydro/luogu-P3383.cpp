#include <bits/stdc++.h>
using namespace std;

static const int IN_BUF_SIZE = 1 << 20;
static char in_buf[IN_BUF_SIZE];
static int in_pos = 0, in_len = 0;

inline int readChar() {
    if (in_pos >= in_len) {
        in_len = (int)fread(in_buf, 1, IN_BUF_SIZE, stdin);
        in_pos = 0;
        if (in_len == 0) return -1;
    }
    return (unsigned char)in_buf[in_pos++];
}

inline int readInt() {
    int c = readChar();
    while (c <= ' ' && c != -1) c = readChar();
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

static const int OUT_BUF_SIZE = 1 << 20;
static char out_buf[OUT_BUF_SIZE];
static int out_pos = 0;

inline void flushOut() {
    if (out_pos > 0) {
        fwrite(out_buf, 1, (size_t)out_pos, stdout);
        out_pos = 0;
    }
}

inline void writeInt(int x) {
    char s[12];
    int len = 0;
    if (x == 0) {
        s[len++] = '0';
    } else {
        while (x > 0) {
            s[len++] = (char)('0' + x % 10);
            x /= 10;
        }
    }
    while (len > 0) {
        if (out_pos == OUT_BUF_SIZE) flushOut();
        out_buf[out_pos++] = s[--len];
    }
    if (out_pos == OUT_BUF_SIZE) flushOut();
    out_buf[out_pos++] = '\n';
}

int main() {
    int n = readInt();
    int q = readInt();

    // composite[i] == 1 means 2*i+1 is composite.
    int half = (n + 1) / 2;
    vector<unsigned char> composite((size_t)half, 0);
    composite[0] = 1;

    for (int p = 3; p * p <= n; p += 2) {
        if (composite[p >> 1]) continue;
        int step = p << 1;
        for (int j = p * p; j <= n; j += step) {
            composite[j >> 1] = 1;
        }
    }

    vector<int> primes;
    primes.reserve((size_t)(n / 16 + 10));
    if (n >= 2) primes.push_back(2);

    for (int i = 1; i < half; ++i) {
        if (!composite[i]) {
            primes.push_back(2 * i + 1);
        }
    }

    for (int i = 0; i < q; ++i) {
        int k = readInt();
        writeInt(primes[k - 1]);
    }

    flushOut();
    return 0;
}
