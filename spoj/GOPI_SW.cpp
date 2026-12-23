#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
const int MAXN = 1000000;
static int ansv[MAXN + 1];
int main() {
    ansv[2] = 2;
    ansv[3] = 6;
    for (int i = 4; i <= MAXN; ++i)
        ansv[i] = (long long)ansv[i - 1] * (ansv[i - 1] + 1) % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        printf("%d\n", ansv[n]);
    }
    return 0;
}
