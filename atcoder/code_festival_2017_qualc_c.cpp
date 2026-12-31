#include <cstdio>
#include <cstring>

int main() {
    static char s[100005];
    if (scanf("%100000s", s) != 1) return 0;
    int n = (int)strlen(s);
    int i = 0, j = n - 1;
    long long ans = 0;
    while (i < j) {
        if (s[i] == s[j]) { ++i; --j; }
        else if (s[i] == 'x') { ++i; ++ans; }
        else if (s[j] == 'x') { --j; ++ans; }
        else { printf("-1\n"); return 0; }
    }
    printf("%lld\n", ans);
    return 0;
}
