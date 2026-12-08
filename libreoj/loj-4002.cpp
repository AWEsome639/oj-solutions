// LOJ 4002 「NOIP2023」三值逻辑
// 正向维护每个变量「当前值」= 某个初值变量 xor 奇偶，或一个常量(T/F/U)。
// 执行完 m 条语句后，得到方程 x_i = x_{src_i} xor par_i（或以常量为汇）。
// 函数图：走到「常量 U」或「奇环」的变量被迫为 U，其余都能取 T/F。
// 答案 = 被迫 U 的变量数。O(n+m) / 组。
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    if (FILE *f = fopen("tribool.in", "r")) {  // LOJ 文件 IO 题
        fclose(f);
        freopen("tribool.in", "r", stdin);
        freopen("tribool.out", "w", stdout);
    }
    int c, T;
    if (scanf("%d %d", &c, &T) != 2) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> src(n + 1), par(n + 1), cst(n + 1, -1);  // cst: -1 none, 0 T, 1 F, 2 U
        for (int i = 1; i <= n; i++) src[i] = i;
        char op[8];
        int i, j;
        for (int t = 0; t < m; t++) {
            scanf("%s", op);
            if (op[0] == 'T') {
                scanf("%d", &i);
                cst[i] = 0; src[i] = 0; par[i] = 0;
            } else if (op[0] == 'F') {
                scanf("%d", &i);
                cst[i] = 1; src[i] = 0; par[i] = 0;
            } else if (op[0] == 'U') {
                scanf("%d", &i);
                cst[i] = 2; src[i] = 0; par[i] = 0;
            } else if (op[0] == '+') {
                scanf("%d %d", &i, &j);
                cst[i] = cst[j]; src[i] = src[j]; par[i] = par[j];
            } else {  // '-'
                scanf("%d %d", &i, &j);
                if (cst[j] >= 0) {
                    cst[i] = (cst[j] == 2 ? 2 : 1 - cst[j]);
                    src[i] = 0; par[i] = 0;
                } else {
                    cst[i] = -1; src[i] = src[j]; par[i] = par[j] ^ 1;
                }
            }
        }
        // st: 0 未定, 1 可确定(T/F), 2 必为 U, 3 当前路径上
        vector<int> st(n + 1, 0), path;
        for (int s = 1; s <= n; s++) {
            if (st[s]) continue;
            path.clear();
            int v = s;
            while (true) {
                if (cst[v] >= 0) { st[v] = (cst[v] == 2 ? 2 : 1); break; }
                if (st[v] == 1 || st[v] == 2) break;
                if (st[v] == 3) {  // 找到环
                    int pos = 0;
                    while (path[pos] != v) pos++;
                    int xr = 0;
                    for (int k = pos; k < (int)path.size(); k++) xr ^= par[path[k]];
                    int val = (xr == 0 ? 1 : 2);
                    for (int k = pos; k < (int)path.size(); k++) st[path[k]] = val;
                    path.resize(pos);
                    break;
                }
                st[v] = 3;
                path.push_back(v);
                v = src[v];
            }
            for (int k = (int)path.size() - 1; k >= 0; k--) st[path[k]] = st[src[path[k]]];
        }
        long long ans = 0;
        for (int i = 1; i <= n; i++) if (st[i] == 2) ans++;
        printf("%lld\n", ans);
    }
    return 0;
}
