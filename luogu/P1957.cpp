// P1957 口算练习题：首行 i，之后 i 行每行三数据(a/b/c x y)或两数据(x y)，沿用上次运算
#include <cstdio>
#include <cstdlib>

static int digits(int x) {
    int d = 0;
    if (x < 0) { d = 1; x = -x; }
    if (x == 0) return d + 1;
    while (x) { ++d; x /= 10; }
    return d;
}

int main() {
    int i;
    if (scanf("%d", &i) != 1) return 0;
    char line[8192];
    fgets(line, sizeof line, stdin);   // 吃掉首行余下内容
    char op = 'a';
    int done = 0;
    while (done < i && fgets(line, sizeof line, stdin)) {
        int x = -1, y = -1;
        char t = 0, nop = 0;
        if (sscanf(line, " %c %d %d", &t, &x, &y) == 3 && (t == 'a' || t == 'b' || t == 'c')) {
            nop = t;
        } else {
            x = y = -1;
            if (sscanf(line, "%d %d", &x, &y) != 2) continue;  // 空行跳过
        }
        if (nop) op = nop;
        int r = (op == 'a') ? x + y : (op == 'b') ? x - y : x * y;
        char sym = (op == 'a') ? '+' : (op == 'b') ? '-' : '*';
        printf("%d%c%d=%d\n", x, sym, y, r);
        printf("%d\n", digits(x) + 1 + digits(y) + 1 + digits(r));
        ++done;
    }
    return 0;
}
