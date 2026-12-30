#include <cstdio>
#include <vector>
using namespace std;
const int MOD = 30041975;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    static int R[2005][2005]; // R[n][k]: perms of n with k alternating runs
    R[1][0] = 1;
    R[2][1] = 2;
    for (int n = 3; n <= 2000; n++) {
        for (int k = 1; k <= n - 1; k++) {
            long long v = (long long)k * R[n-1][k] % MOD;
            if (k >= 1) v = (v + 2LL * R[n-1][k-1]) % MOD;
            if (k >= 2) v = (v + (long long)(n - k) * R[n-1][k-2]) % MOD;
            R[n][k] = (int)(v % MOD);
        }
    }
    while (t--) {
        int n, k;
        scanf("%d %d", &n, &k);
        // turns = runs - 1 >= k  => runs >= k+1
        long long s = 0;
        for (int r = k + 1; r <= n; r++) s += R[n][r];
        printf("%d\n", (int)(s % MOD));
    }
    return 0;
}
