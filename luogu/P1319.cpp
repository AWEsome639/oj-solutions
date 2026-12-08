// P1319 Compression technique (decode an RLE dot matrix)
// The first number is N; the remaining numbers alternate run lengths of 0 and 1,
// starting with a run of zeros. Rebuild the N by N matrix and print it row by row
// with no spaces between the characters.
// Pure ASCII source. C++14. N is between 3 and 200.
#include <cstdio>

char out[40005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int total = n * n;
    int pos = 0;
    int digit = 0;
    int run;
    while (pos < total && scanf("%d", &run) == 1) {
        for (int i = 0; i < run && pos < total; ++i) {
            out[pos++] = (char)('0' + digit);
        }
        digit ^= 1;
    }
    for (int i = pos; i < total; ++i) out[i] = '0';
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) putchar(out[i * n + j]);
        putchar('\n');
    }
    return 0;
}
