// loj-2069 「SDOI2016」齿轮
// 题意：给出 M 条“u 转 x 圈时 v 转 y 圈”的传动约束（y 可负表示反向），
//       问 N 个齿轮能否同时转动（即所有约束是否相容）。
// 做法：把传动比看成有理数。每个齿轮相对所在连通块根赋值 v[i]，
//       约束 (u,v,x,y) 推出 v[v] = v[u] * y / x。
//       为避免浮点误差/大数溢出，把有理数拆成 25 个 <=100 的质数的指数向量 + 符号位，
//       沿 BFS 赋值并逐边校验：向量与符号完全一致则相容，否则矛盾。
//       复杂度 O(T * (N + M) * 25)。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
using namespace std;

static const int PR[25] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
                           43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

struct Edge {
    int to;
    int num[25];  // 边权 y/x 的分子部分指数（y 的符号单独处理）
    int den[25];  // 边权 x 的指数
    int sgn;      // y 的符号 +-1
};

int n, m;
vector<Edge> g[1005];

void factor(int val, int out[25]) {
    for (int i = 0; i < 25; i++) out[i] = 0;
    int v = val < 0 ? -val : val;
    for (int i = 0; i < 25 && v > 1; i++) {
        while (v % PR[i] == 0) {
            out[i]++;
            v /= PR[i];
        }
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        scanf("%d %d", &n, &m);
        for (int i = 1; i <= n; i++) g[i].clear();
        for (int i = 0; i < m; i++) {
            int u, v, x, y;
            scanf("%d %d %d %d", &u, &v, &x, &y);
            Edge e1, e2;
            e1.to = v;
            factor(y, e1.num);
            factor(x, e1.den);
            e1.sgn = (y > 0) ? 1 : -1;
            g[u].push_back(e1);
            e2.to = u;
            factor(y, e2.den);  // 反向：x/y
            factor(x, e2.num);
            e2.sgn = e1.sgn;    // 1/(y/x) 的符号与 y 相同
            g[v].push_back(e2);
        }
        // exp[i] = 齿轮 i 相对根的值（有理数）的指数向量；sg[i] 符号
        static int expv[1005][25];
        static int sg[1005];
        static char vis[1005];
        memset(vis, 0, sizeof(char) * (n + 1));
        bool ok = true;
        for (int s = 1; s <= n && ok; s++) {
            if (vis[s]) continue;
            vis[s] = 1;
            memset(expv[s], 0, sizeof(expv[s]));
            sg[s] = 1;
            queue<int> q;
            q.push(s);
            while (!q.empty() && ok) {
                int u = q.front();
                q.pop();
                for (size_t k = 0; k < g[u].size() && ok; k++) {
                    const Edge &e = g[u][k];
                    int want[25];
                    for (int i = 0; i < 25; i++)
                        want[i] = expv[u][i] + e.num[i] - e.den[i];
                    int ws = sg[u] * e.sgn;
                    int v = e.to;
                    if (!vis[v]) {
                        vis[v] = 1;
                        for (int i = 0; i < 25; i++) expv[v][i] = want[i];
                        sg[v] = ws;
                        q.push(v);
                    } else {
                        if (sg[v] != ws) {
                            ok = false;
                            break;
                        }
                        for (int i = 0; i < 25; i++)
                            if (expv[v][i] != want[i]) {
                                ok = false;
                                break;
                            }
                    }
                }
            }
        }
        printf("Case #%d: %s\n", tc, ok ? "Yes" : "No");
    }
    return 0;
}
