// LOJ 10181 「一本通 5.5 练习 2」绿色通道
// 二分最长空题段 L，判定：把第 i 题选做时的最小耗时 dp[i]，
// dp[i] = a[i] + min(dp[j]), j ∈ [i-L-1, i-1]（dp[0]=0 作虚拟起点），
// 用单调队列维护窗口最小值；只要存在 i ∈ [n-L, n] 使 dp[i] <= t 即可行。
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
const int MAXN = 50005;
int n;
ll t;
int a[MAXN];
ll dp[MAXN];
int dq[MAXN];   // 单调队列存下标

bool ok(int L) {
    int head = 0, tail = 0;   // [head, tail)
    dp[0] = 0;
    dq[tail++] = 0;
    for (int i = 1; i <= n; i++) {
        int low = i - L - 1;              // 允许的前驱下界
        while (head < tail && dq[head] < low) head++;
        if (head == tail) return false;   // 理论上不会发生（i-1 总在窗口内）
        dp[i] = dp[dq[head]] + a[i];
        while (head < tail && dp[dq[tail - 1]] >= dp[i]) tail--;
        dq[tail++] = i;
    }
    int from = max(1, n - L);
    for (int i = from; i <= n; i++)
        if (dp[i] <= t) return true;
    return L >= n;   // 一题不写也合法
}

int main() {
    if (scanf("%d %lld", &n, &t) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    int lo = 0, hi = n, ans = n;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (ok(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    printf("%d\n", ans);
    return 0;
}
