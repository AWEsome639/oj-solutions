// Luogu P1591 Digit count in factorial
// t test cases, each asks how many times digit a occurs in n! with
// n up to 1000. Compute n! as a decimal digit array by repeated
// multiplication by small integers, then count the wanted digit.
#include <cstdio>
#include <cstring>
using namespace std;
int d[3005];
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, a;
        if (scanf("%d %d", &n, &a) != 2) return 0;
        memset(d, 0, sizeof(d));
        d[0] = 1;
        int len = 1;
        for (int i = 2; i <= n; i++) {
            int carry = 0;
            for (int j = 0; j < len; j++) {
                int cur = d[j] * i + carry;
                d[j] = cur % 10;
                carry = cur / 10;
            }
            while (carry > 0) {
                d[len++] = carry % 10;
                carry /= 10;
            }
        }
        int cnt = 0;
        for (int j = 0; j < len; j++) {
            if (d[j] == a) cnt++;
        }
        printf("%d\n", cnt);
    }
    return 0;
}
