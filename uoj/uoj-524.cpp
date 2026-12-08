// UOJ #524 [Meituan Cup 2020] Program Decryption
// t=1: small.cpp -- sum of (i xor j) over all inversions (i<j, a[i]>a[j]), 1-indexed
// t=2: large.cpp -- elementwise 30-bit GF(2) linear map, uniquely determined by large.in/out
#include <cstdio>
#include <cstdlib>

static const unsigned int M[30] = {
    715691646u,
    214321709u,
    447761511u,
    177702240u,
    934931634u,
    711526714u,
    754600832u,
    8743461u,
    866951606u,
    540255745u,
    1016483094u,
    809773819u,
    125335892u,
    937048944u,
    1062471968u,
    160768967u,
    548608615u,
    41472655u,
    947494600u,
    207473157u,
    316914785u,
    816181597u,
    576048759u,
    584380850u,
    648835559u,
    188187320u,
    859932010u,
    596199956u,
    163722105u,
    1071925924u
};

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    if (t == 1) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        static int a[1000005];
        for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
        int result = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = i + 1; j <= n; ++j)
                if (a[i] > a[j]) result += (i ^ j);
        printf("%d\n", result);
    } else {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 0; i < n; ++i) {
            unsigned int x;
            if (scanf("%u", &x) != 1) return 0;
            unsigned int y = 0;
            for (int b = 0; b < 30; ++b)
                if (__builtin_parity(x & M[b])) y |= (1u << b);
            printf("%u\n", y);
        }
    }
    return 0;
}
