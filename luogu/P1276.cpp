// P1276 校门外的树（增强版）
// 状态：0 = 原有树（从未被砍）  1 = 空穴（被砍，无苗）  2 = 树苗
// 砍 [A,B]：凡状态 2 的计入「种上又被砍掉」；全部置 1
// 种 [C,D]：凡状态 1 的置 2
#include <cstdio>
static unsigned char st[10005];
int main() {
    int L, N;
    if (scanf("%d %d", &L, &N) != 2) return 0;
    for (int i = 0; i <= L; ++i) st[i] = 0;
    long long cutSapling = 0;
    for (int k = 0; k < N; ++k) {
        int op, a, b;
        scanf("%d %d %d", &op, &a, &b);
        if (a > b) { int t = a; a = b; b = t; }
        if (op == 0) {
            for (int i = a; i <= b; ++i) {
                if (st[i] == 2) ++cutSapling;
                st[i] = 1;
            }
        } else {
            for (int i = a; i <= b; ++i)
                if (st[i] == 1) st[i] = 2;
        }
    }
    long long left = 0;
    for (int i = 0; i <= L; ++i) if (st[i] == 2) ++left;
    printf("%lld\n%lld\n", left, cutSapling);
    return 0;
}
