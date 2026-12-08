// P1755 斐波那契的拆分：把 n 拆成若干 Fibonacci 数之和
// 贪心：每次取 ≤ 剩余量的最大 Fibonacci（即 Zeckendorf 表示），个数最少且「右边尽量大」
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    static long long fib[64];
    int cnt = 0;
    fib[cnt++] = 1; fib[cnt++] = 2;
    while (fib[cnt-1] + fib[cnt-2] <= 1000000000LL) { fib[cnt] = fib[cnt-1] + fib[cnt-2]; ++cnt; }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        long long n;
        scanf("%lld", &n);
        vector<long long> parts;
        long long rem = n;
        while (rem > 0) {
            int k = (int)(upper_bound(fib, fib + cnt, rem) - fib) - 1;
            parts.push_back(fib[k]);
            rem -= fib[k];
        }
        sort(parts.begin(), parts.end());
        printf("%lld=%lld", n, parts[0]);
        for (size_t i = 1; i < parts.size(); ++i) printf("+%lld", parts[i]);
        printf("\n");
    }
    return 0;
}
