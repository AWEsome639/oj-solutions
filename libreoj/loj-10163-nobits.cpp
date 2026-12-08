// LOJ-10163 「一本通 5.3 例 1」Amount of Degrees (NEERC 2000 / Ural 1057)
// 求 [X,Y] 中「恰好等于 K 个互不相等的 B 的整数次幂之和」的整数个数。
// 等价于：B 进制表示的数字位只含 0/1，且 1 的个数恰为 K。
// 做法：数位统计 count(N) = [1,N] 内满足条件的个数，答案 = count(Y) - count(X-1)。
// 逐位确定：某一位取 0（严格小于 N 的该位）后，剩余位自由，用组合数 C(rem, need) 累加。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
ll C[40][40];
void initC() {
    for (int i = 0; i < 40; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = C[i-1][j-1] + (j <= i-1 ? C[i-1][j] : 0);
    }
}
ll ways(int rem, int need) {              // rem 个自由位里放 need 个 1 的方案数
    if (need < 0 || need > rem) return 0;
    if (rem < 0) return need == 0 ? 1 : 0;
    return C[rem][need];
}
ll countUpTo(ll N, int K, int B) {        // [1,N]
    if (N <= 0 || K <= 0) return 0;
    vector<int> d;
    for (ll t = N; t > 0; t /= B) d.push_back((int)(t % B));
    reverse(d.begin(), d.end());          // 高位在前
    int len = (int)d.size();
    ll ans = 0; int ones = 0; bool stopped = false;
    for (int i = 0; i < len && !stopped; i++) {
        int rem = len - i - 1;
        if (d[i] == 0) continue;          // 只能放 0，前缀仍相等
        // 本位放 0 => 严格小于 N，后面自由
        ans += ways(rem, K - ones);
        // 本位放 1 => 若 d[i] == 1 前缀相等继续；若 d[i] > 1 则严格小于、后面自由
        ones++;
        if (ones > K) { stopped = true; break; }
        if (d[i] > 1) { ans += ways(rem, K - ones); stopped = true; break; }
    }
    if (!stopped && ones == K) ans += 1;  // N 本身算一个
    return ans;
}
int main() {
    ll X, Y; int K, B;
    if (scanf("%lld %lld", &X, &Y) != 2) return 0;
    if (scanf("%d %d", &K, &B) != 2) return 0;
    initC();
    printf("%lld\n", countUpTo(Y, K, B) - countUpTo(X - 1, K, B));
    return 0;
}
