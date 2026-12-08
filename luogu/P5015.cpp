// P5015 [NOIP2018 普及组] 标题统计：统计非空格非换行字符数
#include <cstdio>

int main() {
    int c, n = 0;
    while ((c = getchar()) != EOF) {
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') continue;
        ++n;
    }
    printf("%d", n);
    return 0;
}
