#include <bits/stdc++.h>
// bzoj P2275 [Coci2010] HRPA - Fibonacci Nim.
// Rules: n stones; the first player may take any number 1..n of them; after
// that every player takes 1..2*(the number the previous player took) stones;
// whoever takes the last stone wins.
//
// Theory used:
//   * a sub-game position (r stones left, may take at most m) is losing for
//     the player to move exactly when m < z(r), where z(r) is the smallest
//     summand of the Zeckendorf representation of r (greedy decomposition
//     over 1,2,3,5,8,...);
//   * hence taking k stones on the first move wins iff k == n (all stones,
//     immediate win) or 2*k < z(n-k), and the smallest such k is exactly
//     z(n); for a Fibonacci n that value is n itself;
//   * so the program only has to run the greedy decomposition of n and print
//     its last (smallest) summand.
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    long long f[128];
    int cnt = 2;
    f[0] = 1;
    f[1] = 2;
    while (f[cnt - 1] <= 1000000000000000LL) {
        f[cnt] = f[cnt - 1] + f[cnt - 2];
        cnt++;
    }
    long long ans = 0;
    for (int i = cnt - 1; i >= 0; i--) {
        if (f[i] <= n) {
            n -= f[i];
            ans = f[i];
        }
    }
    printf("%lld\n", ans);
    return 0;
}
