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

static const int P[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
long long n;
long long bestNum = 1, bestCnt = 1;

// cur: 当前数；cnt: 约数个数；maxExp: 当前素因子允许的最大指数（指数不升）
static void dfs(int idx, long long cur, long long cnt, int maxExp) {
    if (cnt > bestCnt || (cnt == bestCnt && cur < bestNum)) {
        bestCnt = cnt;
        bestNum = cur;
    }
    if (idx >= 10) return;
    for (int e = 1; e <= maxExp; ++e) {
        if (cur > n / P[idx]) break;
        cur *= P[idx];
        dfs(idx + 1, cur, cnt * (e + 1), e);
    }
}

int main() {
    cin >> n;
    dfs(0, 1, 1, 31);
    cout << bestNum << "\n";
    return 0;
}
