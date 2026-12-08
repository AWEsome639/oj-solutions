// P1583 魔法照片
// 1) 按初始权值降序排序（权值相同则编号小者优先）得到序号 D_i (1..n)
// 2) C_i = (D_i - 1) mod 10 + 1，第 i 类加 E_{C_i}
// 3) 按最终权值降序（相同则编号小者优先）取前 k 个
#include <cstdio>
#include <algorithm>
using namespace std;
struct P { int w, id; };
static P a[20005], b[20005];
static int E[11];
static bool cmpW(const P &x, const P &y) {
    if (x.w != y.w) return x.w > y.w;
    return x.id < y.id;
}
int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= 10; ++i) scanf("%d", &E[i]);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i].w); a[i].id = i; }
    sort(a + 1, a + n + 1, cmpW);
    for (int d = 1; d <= n; ++d) {
        int c = (d - 1) % 10 + 1;
        b[d].w = a[d].w + E[c];
        b[d].id = a[d].id;
    }
    sort(b + 1, b + n + 1, cmpW);
    for (int i = 1; i <= k; ++i) printf("%d%c", b[i].id, i == k ? '\n' : ' ');
    return 0;
}
