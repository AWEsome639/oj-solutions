#include <cstdio>
#include <cstring>

static int lastdigit[5] = {1, 1, 2, 6, 4};   /* last non-zero digit of r! for r=0..4 */
static int twoPow[4] = {1, 2, 4, 8};

static void div5(char *s) {
    int rem = 0, len = (int)strlen(s), w = 0;
    char out[128];
    for (int i = 0; i < len; ++i) {
        int cur = rem * 10 + (s[i] - '0');
        int q = cur / 5;
        rem = cur % 5;
        if (w > 0 || q > 0) out[w++] = (char)('0' + q);
    }
    if (w == 0) { out[w++] = '0'; }
    out[w] = 0;
    strcpy(s, out);
}

int main() {
    char n[128];
    for (int t = 0; t < 5; ++t) {
        if (scanf("%s", n) != 1) return 0;
        int ans = 1;
        while (!(n[0] == '0' && n[1] == 0)) {
            int len = (int)strlen(n);
            int tail = (len >= 2) ? (n[len - 2] - '0') * 10 + (n[len - 1] - '0') : (n[0] - '0');
            int r = tail % 5;
            int qmod4 = (tail % 20) / 5;
            ans = ans * lastdigit[r] % 10;
            ans = ans * twoPow[qmod4] % 10;
            div5(n);
        }
        printf("%d\n", ans);
    }
    return 0;
}
