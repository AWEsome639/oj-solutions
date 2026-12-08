// P1604 B进制星球：B 进制（2..36）大数加法，长度 ≤ 2000
#include <cstdio>
#include <cstring>
#include <cctype>
static char s1[2005], s2[2005];
static int a[2005], b[2005], c[2006];
static int val(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    return toupper((unsigned char)ch) - 'A' + 10;
}
static char chOf(int v) {
    if (v < 10) return (char)('0' + v);
    return (char)('A' + v - 10);
}
int main() {
    int B;
    if (scanf("%d %s %s", &B, s1, s2) != 3) return 0;
    int n1 = (int)strlen(s1), n2 = (int)strlen(s2);
    for (int i = 0; i < n1; ++i) a[n1 - 1 - i] = val(s1[i]);
    for (int i = 0; i < n2; ++i) b[n2 - 1 - i] = val(s2[i]);
    int n = n1 > n2 ? n1 : n2;
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int s = a[i] + b[i] + carry;
        c[i] = s % B; carry = s / B;
    }
    int len = n;
    while (carry) { c[len++] = carry % B; carry /= B; }
    while (len > 1 && c[len - 1] == 0) --len;
    for (int i = len - 1; i >= 0; --i) putchar(chOf(c[i]));
    putchar('\n');
    return 0;
}
