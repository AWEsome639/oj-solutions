#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static const int BASE = 1000000000;
static int limb[400];
static char out[4000];
static char buf[1 << 22];
static int blen = 0;

static void flushAll() { fwrite(buf, 1, blen, stdout); blen = 0; }
static void putc(char c) { if (blen + 1 >= (1 << 22)) flushAll(); buf[blen++] = c; }
static void putsRaw(const char *s) { while (*s) putc(*s++); }

int main(){
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int x, n;
        scanf("%d %d", &x, &n);
        // numerator = x^n, kept in base 1e9 limbs, little endian
        int len = 1;
        limb[0] = 1;
        for (int i = 0; i < n; ++i) {
            long long carry = 0;
            for (int j = 0; j < len; ++j) {
                long long v = (long long)limb[j] * x + carry;
                limb[j] = (int)(v % BASE);
                carry = v / BASE;
            }
            while (carry > 0) { limb[len++] = (int)(carry % BASE); carry /= BASE; }
        }
        // subtract one (numerator x^n >= 4, no borrow issue beyond first limb)
        int k = 0;
        while (limb[k] == 0) { limb[k] = BASE - 1; ++k; }
        limb[k] -= 1;
        while (len > 1 && limb[len-1] == 0) --len;
        // print most significant limb without padding, rest with %09d
        int p = 0;
        p += sprintf(out + p, "%d", limb[len-1]);
        for (int j = len - 2; j >= 0; --j) p += sprintf(out + p, "%09d", limb[j]);
        for (int j = 0; j < p; ++j) putc(out[j]);
        putc('/');
        p = sprintf(out, "%d", x - 1);
        for (int j = 0; j < p; ++j) putc(out[j]);
        putc('\n');
    }
    flushAll();
    return 0;
}
