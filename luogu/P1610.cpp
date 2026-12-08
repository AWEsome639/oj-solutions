// P1610 鸿山洞的灯：排序后，若某灯的「当前左右邻居」距离 ≤ dist，就能关掉它。
// 首尾两盏必须亮着。贪心：从左到右，能关就关（关掉后左邻居不变，右邻居取原始 i+1）。
#include <cstdio>
#include <algorithm>
using namespace std;
static long long p[100005];
int main() {
    int n;
    long long dist;
    if (scanf("%d %lld", &n, &dist) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &p[i]);
    sort(p, p + n);
    if (n <= 2) { printf("0\n"); return 0; }
    int cnt = 0, prev = 0;                 // prev = 左边最近的「还亮着」的下标
    for (int i = 1; i <= n - 2; ++i) {
        if (p[i + 1] - p[prev] <= dist) ++cnt;   // 关掉 i，prev 不变
        else prev = i;                            // 留着 i
    }
    printf("%d\n", cnt);
    return 0;
}
