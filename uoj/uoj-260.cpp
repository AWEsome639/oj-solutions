#include <cstdio>

static char ori[100005];
static char name[100005][16];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        int o;
        scanf("%d %15s", &o, name[i]);
        ori[i] = (char)o;
    }
    int cur = 0;
    for (int i = 0; i < m; ++i) {
        int a, s;
        scanf("%d %d", &a, &s);
        s %= n;
        if ((a ^ ori[cur]) == 0)
            cur = (cur - s + n) % n;   /* 同向 -> 逆时针序里往回走 */
        else
            cur = (cur + s) % n;
    }
    printf("%s\n", name[cur]);
    return 0;
}
