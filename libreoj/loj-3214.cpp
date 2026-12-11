#include <cstdio>
#include <cstring>
typedef unsigned long long u64;
char s[64];
u64 ways[64];
int main() {
    if (scanf("%s", s) != 1) return 0;
    int L = (int)strlen(s);
    ways[0] = 1;
    for (int i = 0; i < L; i++) {
        if (!ways[i]) continue;
        int d = s[i] - '0';
        ways[i + 1] += ways[i] * (u64)(d + 1);
        if (i + 1 < L && s[i] != '0') {
            int v = d * 10 + (s[i + 1] - '0');
            if (v <= 18) ways[i + 2] += ways[i] * (u64)(19 - v);
        }
    }
    printf("%llu\n", ways[L]);
    return 0;
}
