#include <cstdio>
#include <vector>

using namespace std;

/* x can be reported iff no divisor of x (x itself included) contains the
   digit 7 in decimal. Sieve: for every y containing 7, mark all its
   multiples. Then sweep downwards to record "smallest reportable value
   >= i". This problem uses file IO (number.in / number.out). */
static const int LIM = 10500000;

int main() {
    freopen("number.in", "r", stdin);
    freopen("number.out", "w", stdout);

    vector<unsigned char> has7(LIM + 2, 0), bad(LIM + 2, 0);
    has7[0] = 0;
    for (int v = 1; v <= LIM; ++v) {
        if (v % 10 == 7 || has7[v / 10]) has7[v] = 1;
        if (has7[v]) for (int m = v; m <= LIM; m += v) bad[m] = 1;
    }
    vector<int> nxt(LIM + 1, -1);
    int last = -1;
    for (int v = LIM; v >= 1; --v) {
        if (!bad[v]) last = v;
        nxt[v] = last;
    }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int x;
        scanf("%d", &x);
        if (x <= LIM && bad[x]) printf("-1\n");
        else printf("%d\n", x + 1 <= LIM ? nxt[x + 1] : -1);
    }
    return 0;
}
