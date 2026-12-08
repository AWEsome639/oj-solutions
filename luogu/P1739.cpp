// P1739 表达式括号匹配：扫到 '@' 结束，计数左右圆括号（'(' +1，')' -1，中途为负即不匹配）
#include <cstdio>
int main() {
    int d = 0;
    char c;
    bool ok = true;
    while (scanf("%c", &c) == 1 && c != '@') {
        if (c == '(') ++d;
        else if (c == ')') { --d; if (d < 0) ok = false; }
    }
    printf("%s\n", (ok && d == 0) ? "YES" : "NO");
    return 0;
}
