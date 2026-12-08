// P5730 Display screen (5 x 3 dot matrix digits)
// Each digit is drawn on 5 rows of 3 characters, using 'X' for light and '.' for dark.
// Digits are separated by exactly one '.' column; there is no trailing separator.
// Pure ASCII source. C++14. The number has at most 100 digits.
#include <cstdio>
#include <cstring>

const char *pat[10][5] = {
    {"XXX", "X.X", "X.X", "X.X", "XXX"},
    {"..X", "..X", "..X", "..X", "..X"},
    {"XXX", "..X", "XXX", "X..", "XXX"},
    {"XXX", "..X", "XXX", "..X", "XXX"},
    {"X.X", "X.X", "XXX", "..X", "..X"},
    {"XXX", "X..", "XXX", "..X", "XXX"},
    {"XXX", "X..", "XXX", "X.X", "XXX"},
    {"XXX", "..X", "..X", "..X", "..X"},
    {"XXX", "X.X", "XXX", "X.X", "XXX"},
    {"XXX", "X.X", "XXX", "..X", "XXX"}
};

int main() {
    int n;
    char s[205];
    if (scanf("%d", &n) != 1) return 0;
    if (scanf("%s", s) != 1) return 0;
    int len = (int)strlen(s);
    if (n < len) n = len;
    for (int row = 0; row < 5; ++row) {
        for (int i = 0; i < n; ++i) {
            if (i > 0) printf(".");
            int d = s[i] - '0';
            printf("%s", pat[d][row]);
        }
        printf("\n");
    }
    return 0;
}
