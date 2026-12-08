// P5733 【深基6.例1】自动修正
#include <cstdio>
#include <cstring>

int main() {
    char s[512];
    if (!fgets(s, sizeof s, stdin)) return 0;
    int n = (int)strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = 0;
    for (int i = 0; i < n; ++i)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = (char)(s[i] - 'a' + 'A');
    fputs(s, stdout);
    return 0;
}
