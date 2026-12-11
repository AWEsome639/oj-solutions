#include <cstdio>

static const int LIM = 11000000;
static unsigned char bad[LIM + 1];
static int nxt[LIM + 2];

static bool hasSeven(int x) {
    while (x > 0) {
        if (x % 10 == 7) return true;
        x /= 10;
    }
    return false;
}

int main() {
    freopen("number.in", "r", stdin);
    freopen("number.out", "w", stdout);
    for (int i = 1; i <= LIM; ++i) {
        if (hasSeven(i)) {
            for (int j = i; j <= LIM; j += i) bad[j] = 1;
        }
    }
    nxt[LIM] = bad[LIM] ? LIM + 1 : LIM;
    for (int i = LIM - 1; i >= 1; --i) nxt[i] = bad[i] ? nxt[i + 1] : i;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int x;
        scanf("%d", &x);
        if (bad[x]) {
            printf("-1\n");
        } else {
            printf("%d\n", nxt[x + 1]);
        }
    }
    return 0;
}
