#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MAXN = 1000000;
    static int phi[MAXN + 1];
    for (int i = 0; i <= MAXN; i++) phi[i] = i;
    for (int i = 2; i <= MAXN; i++) {
        if (phi[i] == i) {
            for (int j = i; j <= MAXN; j += i) phi[j] -= phi[j] / i;
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        printf("%d\n", phi[n]);
    }
    return 0;
}
