#include <cstdio>
#include <cstring>

static int n;
static int d[205];
static int prime[205], pc;

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &d[i]);

    if (n == 1) {
        printf("%d\n", d[1] == 0 ? 1 : 0);
        return 0;
    }

    long long sum = 0;
    bool bad = false;
    for (int i = 1; i <= n; i++) {
        if (d[i] < 1) bad = true;
        sum += d[i];
    }
    if (bad || sum != 2LL * (n - 1)) {
        printf("0\n");
        return 0;
    }

    char isc[205];
    memset(isc, 0, sizeof(isc));
    for (int i = 2; i <= 160; i++) {
        if (!isc[i]) {
            prime[pc++] = i;
            for (int j = i * i; j <= 160; j += i) isc[j] = 1;
        }
    }

    long long res = 1;
    int top = n - 2;
    for (int i = 0; i < pc; i++) {
        int p = prime[i];
        long long e = 0;
        for (long long k = p; k <= top; k *= p) e += top / k;
        for (int j = 1; j <= n; j++) {
            int m = d[j] - 1;
            for (long long k = p; k <= m; k *= p) e -= m / k;
        }
        for (int t = 0; t < e; t++) res *= p;
    }
    printf("%lld\n", res);
    return 0;
}
