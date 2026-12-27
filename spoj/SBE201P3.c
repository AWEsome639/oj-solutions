#include <stdio.h>
#include <string.h>
static char s[1000006];
int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%s", s) != 1) break;
        int n = (int)strlen(s), ok = 1;
        for (int i = 0; i < n / 2; ++i) {
            if (s[i] != s[n - 1 - i]) { ok = 0; break; }
        }
        printf("%d\n", ok);
    }
    return 0;
}
