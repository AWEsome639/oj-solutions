// P1838 三子棋I：棋盘
//   1 2 3
//   4 5 6
//   7 8 9
// 小 a 先手（x），uim 后手（o）。按落子顺序走，某人成三连即判胜
#include <cstdio>
static const int L[8][3] = {{1,2,3},{4,5,6},{7,8,9},{1,4,7},{2,5,8},{3,6,9},{1,5,9},{3,5,7}};
static int b[10];
static bool win(int who) {
    for (int k = 0; k < 8; ++k)
        if (b[L[k][0]] == who && b[L[k][1]] == who && b[L[k][2]] == who) return true;
    return false;
}
int main() {
    char s[64];
    if (scanf("%s", s) != 1) return 0;
    for (int i = 0; s[i]; ++i) {
        int p = s[i] - '0';
        int who = (i % 2 == 0) ? 1 : 2;      // 1 = xiaoa, 2 = uim
        b[p] = who;
        if (win(who)) { printf("%s\n", who == 1 ? "xiaoa wins." : "uim wins."); return 0; }
    }
    printf("drew.\n");
    return 0;
}
