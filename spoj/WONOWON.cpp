#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<bool> isPrime(n + 1, true);
    if (n >= 0) isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= n; ++i)
        if (isPrime[i]) for (int j = i * i; j <= n; j += i) isPrime[j] = false;
    int answer = 0;
    for (int p = 3; p <= n; p += 2) {
        if (!isPrime[p] || p == 5) continue;
        int targetLen = p - 2;
        if (targetLen < 3) continue;
        int targetM = (targetLen - 1) / 2; // length = 2*m+1
        int rem = 0;
        int m = 0;
        for (m = 1; m <= targetM; ++m) {
            if (m == 1) rem = 101 % p;
            else rem = (int)((1LL * rem * 100 + 1) % p);
            if (rem == 0) break;
        }
        if (m == targetM && rem == 0) ++answer;
    }
    printf("%d\n", answer);
    return 0;
}
