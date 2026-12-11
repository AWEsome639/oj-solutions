#include <cstdio>

int a[18], b[18];

int main() {
    for (int i = 0; i < 18; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < 18; ++i) scanf("%d", &b[i]);
    int ta = 0, tb = 0;
    for (int i = 0; i < 18; ++i) {
        ta += a[i];
        tb += b[i];
    }
    if (ta != tb) {
        puts(ta > tb ? "Algosia" : "Bajtek");
        return 0;
    }
    for (int v = 10; v >= 0; --v) {
        int ca = 0, cb = 0;
        for (int i = 0; i < 18; ++i) {
            ca += (a[i] == v);
            cb += (b[i] == v);
        }
        if (ca != cb) {
            puts(ca > cb ? "Algosia" : "Bajtek");
            return 0;
        }
    }
    puts("remis");
    return 0;
}
