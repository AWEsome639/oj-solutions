// LOJ 2423 「NOIP2015」跳石头
// 二分答案：二分「最短跳跃距离」d，判定能否在至多移走 M 块石头的条件下
// 让相邻（含 0 与 L 两个端点）落点间距都不小于 d。
// 判定贪心：从左往右扫，若当前石头到上一个保留点的距离 < d 就移走它；
// 扫完若最后一个保留石到 L 的距离 < d，则这块石头也必须移走（代价 +1）。
// 复杂度 O(N log L)。
#include <cstdio>
#include <vector>

static int L, N, M;
static std::vector<int> rock;   // rock[1..N] 石头位置，rock[N+1] = L 作终点哨兵

static bool check(int d) {
    int removed = 0, last = 0;
    for (int i = 1; i <= N; ++i) {
        if (rock[i] - last < d) {
            ++removed;               // 这块石头离上一个保留点太近，移走
        } else {
            last = rock[i];
        }
    }
    if (L - last < d) ++removed;     // 最后一块保留石离终点太近
    return removed <= M;
}

int main() {
    if (scanf("%d %d %d", &L, &N, &M) != 3) return 0;
    rock.assign(N + 2, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &rock[i]);

    int lo = 1, hi = L, ans = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
