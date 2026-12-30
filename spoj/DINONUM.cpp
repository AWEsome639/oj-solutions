#include <cstdio>
const int MAXV = 1048577;
static int spf[MAXV];
int main() {
    for (int i = 2; i < MAXV; i++) if (!spf[i]) for (int j = i; j < MAXV; j += i) if (!spf[j]) spf[j] = i;
    int n; int tc = 0;
    while (scanf("%d", &n) == 1) {
        tc++;
        int x = n, exps[12], k = 0, tau = 1;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) { x /= p; e++; }
            exps[k++] = e; tau *= (e + 1);
        }
        bool yes = tau >= 9;
        if (yes && k == 2) {
            int a = exps[0], b = exps[1];
            if ((a == 4 && b == 1) || (a == 1 && b == 4)) yes = false;
        }
        printf("Instance %d\n%s\n", tc, yes ? "yes" : "no");
    }
    return 0;
}
