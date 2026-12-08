// P1467 循环数：预处理所有循环数（1..9 中不重复数字组成，最多 9 位），排序后二分
// 判据：从最左位起，每次按当前位的数字走「当前数字」步（循环），
//       途中经过的每位恰好一次，最后回到起点
#include <cstdio>
#include <algorithm>
using namespace std;
static long long nums[1000005];
static int cnt = 0;
static int d[12], L = 0;
static bool isRunaround() {
    bool vis[12] = {false};
    int pos = 0;
    for (int step = 1; step <= L; ++step) {
        pos = (pos + d[pos]) % L;
        if (step == L) return pos == 0;
        if (vis[pos]) return false;
        vis[pos] = true;
    }
    return false;
}
static void dfs(int used, long long val) {
    for (int x = 1; x <= 9; ++x) {
        if (used >> x & 1) continue;
        d[L] = x; ++L;
        if (isRunaround()) nums[cnt++] = val * 10 + x;
        dfs(used | (1 << x), val * 10 + x);
        --L;
    }
}
int main() {
    long long m;
    if (scanf("%lld", &m) != 1) return 0;
    dfs(0, 0);
    sort(nums, nums + cnt);
    int lo = 0, hi = cnt - 1, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (nums[mid] > m) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    if (ans >= 0) printf("%lld\n", nums[ans]);
    return 0;
}
