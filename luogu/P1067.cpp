// Luogu P1067 Polynomial output (NOIP 2009 popular group)
// Print the polynomial exactly: descending powers, skip zero
// coefficients, omit coefficient 1 or -1 on non-constant terms,
// and never print the sign as '+-' or a leading plus.
#include <cstdio>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    bool first = true;
    for (int i = n; i >= 0; i--) {
        int a;
        if (scanf("%d", &a) != 1) return 0;
        if (a == 0) continue;
        if (!first) {
            putchar(a > 0 ? '+' : '-');
        } else if (a < 0) {
            putchar('-');
        }
        int ab = a > 0 ? a : -a;
        if (i == 0) {
            printf("%d", ab);
        } else if (ab != 1) {
            printf("%d", ab);
        }
        if (i >= 1) putchar('x');
        if (i >= 2) printf("^%d", i);
        first = false;
    }
    putchar('\n');
    return 0;
}
