// LOJ 10155 「一本通 5.2 例 3」数字转换
// 筛法求约数和，x -> 约数和 y (y<x) 构成森林，求森林直径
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

static int sumd[50005];
static int d1[50005], d2[50005];  // 最长/次长向下链

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int d = 1; d <= n; ++d)
        for (int m = d + d; m <= n; m += d) sumd[m] += d;
    int ans = 0;
    for (int x = n; x >= 2; --x) {
        if (d1[x] + d2[x] > ans) ans = d1[x] + d2[x];
        int p = sumd[x];
        if (p >= 1 && p < x) {
            int v = d1[x] + 1;
            if (v > d1[p]) { d2[p] = d1[p]; d1[p] = v; }
            else if (v > d2[p]) { d2[p] = v; }
        }
    }
    if (d1[1] + d2[1] > ans) ans = d1[1] + d2[1];
    printf("%d\n", ans);
    return 0;
}
