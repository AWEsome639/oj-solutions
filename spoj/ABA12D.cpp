#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MAXN = 1000000;
    static int sigma[MAXN + 1];
    for (int d = 1; d <= MAXN; ++d)
        for (int m = d; m <= MAXN; m += d) sigma[m] += d;
    int maxSig = 0;
    for (int i = 1; i <= MAXN; ++i) if (sigma[i] > maxSig) maxSig = sigma[i];
    vector<bool> isPrime(maxSig + 1, true);
    if (maxSig >= 0) isPrime[0] = false;
    if (maxSig >= 1) isPrime[1] = false;
    for (int i = 2; (long long)i * i <= maxSig; ++i)
        if (isPrime[i]) for (long long j = (long long)i * i; j <= maxSig; j += i) isPrime[(int)j] = false;
    vector<int> pref(MAXN + 1, 0);
    for (int i = 1; i <= MAXN; ++i) pref[i] = pref[i - 1] + (isPrime[sigma[i]] ? 1 : 0);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int A, B;
        scanf("%d %d", &A, &B);
        if (A > B) swap(A, B);
        printf("%d\n", pref[B] - pref[A - 1]);
    }
    return 0;
}
