// LOJ 10003 「一本通 1.1 例 4」加工生产调度
// Johnson 规则（两台机器流水作业）：A_i < B_i 的排前面，按 A_i 升序；
// 其余排后面，按 B_i 降序。得到顺序后逐件模拟两车间流水线，求出最短总加工时间。
#include <cstdio>
#include <algorithm>

static int n;
static int A[1005], B[1005], ord[1005];
static int g1[1005], g2[1005];

static bool cmp1(int x, int y) {
    if (A[x] != A[y]) return A[x] < A[y];
    return x < y;
}
static bool cmp2(int x, int y) {
    if (B[x] != B[y]) return B[x] > B[y];
    return x < y;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &A[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &B[i]);

    int c1 = 0, c2 = 0;
    for (int i = 1; i <= n; i++) {
        if (A[i] < B[i]) g1[c1++] = i;
        else             g2[c2++] = i;
    }
    std::sort(g1, g1 + c1, cmp1);
    std::sort(g2, g2 + c2, cmp2);

    int tot = 0;
    for (int i = 0; i < c1; i++) ord[tot++] = g1[i];
    for (int i = 0; i < c2; i++) ord[tot++] = g2[i];

    // 模拟：tA 是 A 车间流水线时间，tB 是 B 车间；B 只能等 A 加工完且自己空闲。
    long long tA = 0, tB = 0;
    for (int i = 0; i < n; i++) {
        int id = ord[i];
        tA += A[id];
        if (tB < tA) tB = tA;
        tB += B[id];
    }

    printf("%lld\n", tB);
    for (int i = 0; i < n; i++) printf(i ? " %d" : "%d", ord[i]);
    printf("\n");
    return 0;
}
