#include <bits/stdc++.h>
using namespace std;

// Fast IO
namespace fio {
    const int SZ = 1 << 20;
    char inbuf[SZ], outbuf[SZ];
    int inpos = 0, inlen = 0, outpos = 0;
    inline char nextchar() {
        if (inpos == inlen) {
            inlen = fread(inbuf, 1, SZ, stdin);
            inpos = 0;
            if (!inlen) return EOF;
        }
        return inbuf[inpos++];
    }
    inline void putchar_fast(char c) {
        if (outpos == SZ) {
            fwrite(outbuf, 1, SZ, stdout);
            outpos = 0;
        }
        outbuf[outpos++] = c;
    }
    struct FastInput {
        char c;
        void skipws() { while ((c = nextchar()) != EOF && isspace(c)); }
        void readstr(char *s) {
            skipws();
            int i = 0;
            while (c != EOF && !isspace(c)) {
                s[i++] = c;
                c = nextchar();
            }
            s[i] = 0;
        }
        int readint() {
            skipws();
            int x = 0;
            while (c >= '0' && c <= '9') {
                x = x * 10 + (c - '0');
                c = nextchar();
            }
            return x;
        }
    } in;
    struct FastOutput {
        void flush() {
            if (outpos) fwrite(outbuf, 1, outpos, stdout), outpos = 0;
        }
        ~FastOutput() { flush(); }
        void printstr(const char *s) {
            while (*s) putchar_fast(*s++);
        }
        void printchar(char c) { putchar_fast(c); }
    } out;
}
using fio::in;
using fio::out;

// NTT mod 998244353
const int MOD = 998244353;
const int PRIMROOT = 3;
int modpow(int a, int b) {
    int r = 1;
    while (b) {
        if (b & 1) r = int(1LL * r * a % MOD);
        a = int(1LL * a * a % MOD);
        b >>= 1;
    }
    return r;
}
void ntt(vector<int> &a, bool invert) {
    int n = a.size();
    // Bit-reverse
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(PRIMROOT, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j], v = int(1LL * a[i + j + len / 2] * w % MOD);
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                w = int(1LL * w * wlen % MOD);
            }
        }
    }
    if (invert) {
        int nrev = modpow(n, MOD - 2);
        for (int &x : a) x = int(1LL * x * nrev % MOD);
    }
}

// Multiply two big numbers in base 100 using NTT
void multiply(const vector<int> &a, const vector<int> &b, vector<int> &res) {
    int n = 1;
    int sz = a.size() + b.size() - 1;
    while (n < sz) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n); fb.resize(n);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; ++i) fa[i] = int(1LL * fa[i] * fb[i] % MOD);
    ntt(fa, true);
    res = fa;
    // Handle carries in base 100
    int carry = 0;
    for (int i = 0; i < sz || carry; ++i) {
        if (i == int(res.size())) res.push_back(0);
        long long cur = res[i] + carry;
        res[i] = int(cur % 100);
        carry = int(cur / 100);
    }
    // Remove leading zeros
    while (res.size() > 1 && res.back() == 0) res.pop_back();
}

// Parse string to base-100 little-endian vector
void parse(const char *s, vector<int> &a) {
    int len = strlen(s);
    a.clear();
    for (int i = len; i > 0; i -= 2) {
        int v = s[i - 1] - '0';
        if (i - 2 >= 0) v += 10 * (s[i - 2] - '0');
        a.push_back(v);
    }
    // Remove leading zeros
    while (a.size() > 1 && a.back() == 0) a.pop_back();
}

// Output base-100 little-endian vector as decimal string
void printnum(const vector<int> &a) {
    int n = a.size();
    // Find first nonzero
    int i = n - 1;
    while (i > 0 && a[i] == 0) --i;
    // Print first digit(s)
    char buf[5];
    if (a[i] >= 10) {
        sprintf(buf, "%d", a[i]);
        out.printstr(buf);
    } else {
        out.printchar('0' + a[i]);
    }
    // Print rest as two digits
    for (--i; i >= 0; --i) {
        sprintf(buf, "%02d", a[i]);
        out.printstr(buf);
    }
    out.printchar('\n');
}

const int MAXLEN = 10005;
char sa[MAXLEN], sb[MAXLEN];

int main() {
    int n = in.readint();
    for (int t = 0; t < n; ++t) {
        in.readstr(sa);
        in.readstr(sb);
        // Remove leading zeros
        int la = 0; while (sa[la] == '0') ++la;
        int lb = 0; while (sb[lb] == '0') ++lb;
        if (sa[la] == 0) la--;
        if (sb[lb] == 0) lb--;
        if (sa[la] == 0 || sb[lb] == 0) {
            out.printchar('0');
            out.printchar('\n');
            continue;
        }
        vector<int> a, b, res;
        parse(sa + la, a);
        parse(sb + lb, b);
        multiply(a, b, res);
        printnum(res);
    }
    out.flush();
    return 0;
}
