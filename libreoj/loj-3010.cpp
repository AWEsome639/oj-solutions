// LOJ-3010 「JOI 2019 Final」勇者比太郎
// 统计四元组 (i,j,k,l)：i<k, j<l，格子 (i,j)='J'、(i,l)='O'、(k,j)='I'。
// 枚举 (i,j) 作为 J：需要"第 i 行 j 右侧的 O 个数" x "第 j 列 i 下方的 I 个数"。
// 行从下往上扫，维护 cntI[j]（该列当前行下方的 I 个数），每行内从右往左维护右侧 O 个数，O(HW)。
#include <cstdio>
#include <cstring>

static char g[3000][3001];
static int cntI[3000];

int main() {
    int H, W;
    if (scanf("%d %d", &H, &W) != 2) return 0;
    for (int i = 0; i < H; i++) scanf("%s", g[i]);
    long long ans = 0;
    for (int i = H - 1; i >= 0; i--) {
        int rO = 0;  // 当前行中，列号 > j 的 'O' 个数
        for (int j = W - 1; j >= 0; j--) {
            char c = g[i][j];
            if (c == 'J')
                ans += (long long)cntI[j] * rO;
            else if (c == 'O')
                ++rO;
            else if (c == 'I')
                ++cntI[j];
        }
    }
    printf("%lld\n", ans);
    return 0;
}
