// P1259 黑白棋子的移动
// 递归：n>4 时两刀把规模降到 n-1，n=4 时用固定 5 步收尾
//   n>4: 先把 (n-1, n) 这两个（0-indexed）搬到末尾空位 (2n, 2n+1)
//        再把 (2n-2, 2n-1) 搬到刚空出的 (n-1, n)
//   n==4: 固定序列 (3,4)->(8,9), (7,8)->(3,4), (1,2)->(7,8), (5,6)->(1,2), (0,1)->(6,7)
#include <cstdio>
static char s[210];
static int N;
static void emit() { s[2*N+2] = 0; printf("%s\n", s); }
static void mv(int a, int b, int c, int d) {
    char x = s[a], y = s[b];
    s[a] = s[b] = '-';
    s[c] = x; s[d] = y;
    emit();
}
static void solve(int n) {
    if (n == 4) {
        mv(3, 4, 8, 9);
        mv(7, 8, 3, 4);
        mv(1, 2, 7, 8);
        mv(6, 7, 1, 2);
        mv(0, 1, 6, 7);
        return;
    }
    mv(n - 1, n, 2 * n, 2 * n + 1);
    mv(2 * n - 2, 2 * n - 1, n - 1, n);
    solve(n - 1);
}
int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; ++i) s[i] = 'o';
    for (int i = N; i < 2 * N; ++i) s[i] = '*';
    s[2 * N] = '-'; s[2 * N + 1] = '-';
    emit();
    if (N >= 4) solve(N);
    return 0;
}
