// P1293 班级聚会：带权中位数。枚举每个城市当聚会地点，算加权距离和，取最小
// 花费相同时取距莫斯科更近（距离更小）的城市
#include <cstdio>
#include <cstdlib>
static int cnt_[155], dist_[155];
static char name[155][64];
int main() {
    int n = 0;
    while (scanf("%d %d %63s", &cnt_[n], &dist_[n], name[n]) == 3) ++n;
    long long bestCost = -1; int bestIdx = -1;
    for (int j = 0; j < n; ++j) {
        long long cost = 0;
        for (int i = 0; i < n; ++i) {
            int d = dist_[i] - dist_[j];
            if (d < 0) d = -d;
            cost += (long long)cnt_[i] * d;
        }
        if (bestCost < 0 || cost < bestCost || (cost == bestCost && dist_[j] < dist_[bestIdx])) {
            bestCost = cost; bestIdx = j;
        }
    }
    printf("%s %lld\n", name[bestIdx], bestCost);
    return 0;
}
