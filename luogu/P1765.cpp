// P1765 手机：按 9 键拼音统计按键次数（0 键按一下出空格）
#include <cstdio>

int main() {
    const char *keys[10] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    int cst[26];
    for (int i = 0; i < 26; ++i) cst[i] = 0;
    for (int k = 2; k <= 9; ++k)
        for (int j = 0; keys[k][j]; ++j) cst[keys[k][j] - 'a'] = j + 1;
    int tot = 0, c;
    while ((c = getchar()) != EOF) {
        if (c >= 'a' && c <= 'z') tot += cst[c - 'a'];
        else if (c == ' ') tot += 1;
    }
    printf("%d", tot);
    return 0;
}
