// LOJ 10023 「一本通 1.3 练习 2」平板涂色
// 状压 + 记忆化搜索：选一种颜色，把当前所有可涂的该色矩形一次性涂掉（闭包）
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <climits>
#include <algorithm>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <functional>
#include <numeric>
#include <bitset>
#include <iostream>
using namespace std;

int n;
int y1_[15], x1_[15], y2_[15], x2_[15], col_[15];
int dep_[15];
int memo[1 << 14];

int dfs(int mask) {
    if (mask == (1 << n) - 1) return 0;
    int &res = memo[mask];
    if (res >= 0) return res;
    res = 1000;
    for (int c = 1; c <= 20; ++c) {
        int m2 = mask;
        bool any = false;
        bool changed = true;
        while (changed) {
            changed = false;
            for (int i = 0; i < n; ++i) {
                if (((m2 >> i) & 1) || col_[i] != c) continue;
                if (dep_[i] & ~m2) continue;
                m2 |= (1 << i);
                changed = true;
                any = true;
            }
        }
        if (!any) continue;
        int v = 1 + dfs(m2);
        if (v < res) res = v;
    }
    return res;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        int a, b, c, d, e;
        if (scanf("%d %d %d %d %d", &a, &b, &c, &d, &e) != 5) return 0;
        if (a > c) swap(a, c);
        if (b > d) swap(b, d);
        y1_[i] = a; x1_[i] = b; y2_[i] = c; x2_[i] = d; col_[i] = e;
    }
    for (int i = 0; i < n; ++i) {
        dep_[i] = 0;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            // j 紧靠 i 上方：j 的下边 == i 的上边，且 x 区间有正长度交叠
            if (y2_[j] == y1_[i] && max(x1_[i], x1_[j]) < min(x2_[i], x2_[j]))
                dep_[i] |= (1 << j);
        }
    }
    memset(memo, -1, sizeof(memo));
    printf("%d\n", dfs(0));
    return 0;
}
