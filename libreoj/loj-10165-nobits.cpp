// LOJ 10165 「一本通 5.3 例 3」Windy 数
// 数位 DP：统计 <= X 的 Windy 数个数，答案 = count(B) - count(A-1)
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

int d[12], L;
ll memo[12][11][2][2]; // pos, last(10=none), started, tight

ll dfs(int pos, int last, int started, int tight) {
    if (pos == L) return started ? 1 : 0;
    ll &res = memo[pos][last][started][tight];
    if (res != -1) return res;
    res = 0;
    int up = tight ? d[pos] : 9;
    for (int x = 0; x <= up; ++x) {
        int nt = tight && (x == up);
        if (!started && x == 0) {
            res += dfs(pos + 1, 10, 0, nt);
        } else {
            if (started && abs(x - last) < 2) continue;
            res += dfs(pos + 1, x, 1, nt);
        }
    }
    return res;
}

ll countWindy(ll X) {
    if (X <= 0) return 0;
    L = 0;
    while (X) { d[L++] = (int)(X % 10); X /= 10; }
    reverse(d, d + L);
    memset(memo, -1, sizeof(memo));
    return dfs(0, 10, 0, 1);
}

int main() {
    ll A, B;
    if (scanf("%lld %lld", &A, &B) != 2) return 0;
    printf("%lld\n", countWindy(B) - countWindy(A - 1));
    return 0;
}
