// loj-2358 「NOIP2016」玩具谜题
// 题意：n 个玩具小人逆时针围成一圈，每个小人朝向圈内(0)/圈外(1)。
//       依次执行 m 条指令 (a,s)：a=0 向左数 s 个，a=1 向右数 s 个。
//       面朝圈内时左=顺时针、右=逆时针；面朝圈外时相反。
//       输出从第 1 个小人开始执行完所有指令后到达的小人的职业。
// 做法：纯模拟。下标按逆时针递增；顺时针 = 下标减，逆时针 = 下标加。
//       复杂度 O(n + m)。
#include <cstdio>
using namespace std;

static int n, m;
static int face[100005];
static char name[100005][12];

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) scanf("%d %s", &face[i], name[i]);
    int pos = 0;
    for (int i = 0; i < m; i++) {
        int a, s;
        scanf("%d %d", &a, &s);
        s %= n;
        // 左(0) 还是右(1) + 朝内(0) 还是朝外(1) 决定顺/逆时针
        // 朝内：左=顺时针，右=逆时针；朝外：左=逆时针，右=顺时针
        if ((a == 0) == (face[pos] == 0)) {
            // 左&朝内 或 右&朝外 => 顺时针 => 下标减小
            pos = ((pos - s) % n + n) % n;
        } else {
            pos = (pos + s) % n;
        }
    }
    printf("%s\n", name[pos]);
    return 0;
}
