// P1598 垂直柱状图：四行大写字母，输出星号柱状图
#include <cstdio>

int main() {
    int cnt[26];
    for (int i = 0; i < 26; ++i) cnt[i] = 0;
    static char line[8192];
    for (int r = 0; r < 4; ++r) {
        if (!fgets(line, sizeof line, stdin)) break;
        for (char *p = line; *p; ++p)
            if (*p >= 'A' && *p <= 'Z') ++cnt[*p - 'A'];
    }
    int mx = 0;
    for (int i = 0; i < 26; ++i) if (cnt[i] > mx) mx = cnt[i];

    static char row[128];
    for (int lvl = mx; lvl >= 1; --lvl) {
        int r = 0;
        for (int i = 0; i < 26; ++i) {
            row[r++] = (cnt[i] >= lvl) ? '*' : ' ';
            if (i < 25) row[r++] = ' ';
        }
        while (r > 0 && row[r - 1] == ' ') --r;
        row[r] = 0;
        printf("%s\n", row);
    }
    printf("A B C D E F G H I J K L M N O P Q R S T U V W X Y Z\n");
    return 0;
}
