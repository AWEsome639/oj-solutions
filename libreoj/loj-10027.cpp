#include <cstdio>
#include <cstring>
#include <queue>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// 10027 「一本通 1.4 例 2」魔板 (USACO 3.2.5 Magic Squares)
// 状态按顺时针环序存 8 个数：0..3 = 上排左->右，4..7 = 下排右->左。
// 编码 v = sum s[i] * 9^i （每格 1..8，互不相同，无碰撞）。
// 从基本状态 12345678 出发 BFS，按 A,B,C 顺序扩展 =>
// BFS 层内第一条到达路径即字典序最小的最短路。

static int dec(int v, int *s) {
    for (int i = 0; i < 8; ++i) { s[i] = v % 9; v /= 9; }
    return 0;
}
static int enc(const int *s) {
    int v = 0;
    for (int i = 7; i >= 0; --i) v = v * 9 + s[i];
    return v;
}

static int applyOp(int v, int op) {
    int s[8], t[8];
    dec(v, s);
    for (int i = 0; i < 8; ++i) t[i] = s[i];
    if (op == 0) {                      // A: 上下两行整体交换 = 环序反转
        for (int i = 0; i < 8; ++i) t[i] = s[7 - i];
    } else if (op == 1) {               // B: 每行循环右移一格
        for (int i = 0; i < 4; ++i) t[i] = s[(i + 3) % 4];
        for (int i = 0; i < 4; ++i) t[4 + i] = s[4 + (i + 1) % 4];
    } else {                            // C: 中间 2x2 顺时针旋转
        t[1] = s[6]; t[2] = s[1]; t[5] = s[2]; t[6] = s[5];
    }
    return enc(t);
}

int main() {
    int g[8];
    for (int i = 0; i < 8; ++i)
        if (scanf("%d", &g[i]) != 1) return 0;
    int start = 0, target = 0;
    for (int i = 7; i >= 0; --i) start = start * 9 + (i + 1);   // 1,2,...,8
    for (int i = 7; i >= 0; --i) target = target * 9 + g[i];

    unordered_map<int, int> dist, par;
    unordered_map<int, char> how;
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    if (target == start) {
        printf("0\n\n");
        return 0;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int op = 0; op < 3; ++op) {
            int v = applyOp(u, op);
            if (dist.count(v)) continue;
            dist[v] = dist[u] + 1;
            par[v] = u;
            how[v] = (char)('A' + op);
            if (v == target) {
                string path;
                for (int x = v; x != start; x = par[x]) path.push_back(how[x]);
                reverse(path.begin(), path.end());
                printf("%d\n%s\n", dist[v], path.c_str());
                return 0;
            }
            q.push(v);
        }
    }
    printf("-1\n");   // 理论上 8! 个状态全连通，不会走到这里
    return 0;
}
