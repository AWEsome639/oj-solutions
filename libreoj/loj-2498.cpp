// LOJ 2498 「NOIP2014」生活大爆炸版石头剪刀布
// 直接模拟 N 轮：0=剪刀 1=石头 2=布 3=蜥蜴人 4=斯波克
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, NA, NB;
    if (scanf("%d %d %d", &N, &NA, &NB) != 3) return 0;
    vector<int> A(NA), B(NB);
    for (int i = 0; i < NA; ++i) scanf("%d", &A[i]);
    for (int i = 0; i < NB; ++i) scanf("%d", &B[i]);

    // win[x][y] = 1 表示 x 胜 y
    static const int win[5][5] = {
        //  y: 剪 石 布 蜥 斯
        {0, 0, 1, 1, 0},  // x=剪刀
        {1, 0, 0, 1, 0},  // x=石头
        {0, 1, 0, 0, 1},  // x=布
        {0, 0, 1, 0, 1},  // x=蜥蜴人
        {1, 1, 0, 0, 0}   // x=斯波克
    };

    int sa = 0, sb = 0;
    for (int i = 0; i < N; ++i) {
        int x = A[i % NA], y = B[i % NB];
        if (win[x][y]) ++sa;
        else if (win[y][x]) ++sb;
    }
    printf("%d %d\n", sa, sb);
    return 0;
}
