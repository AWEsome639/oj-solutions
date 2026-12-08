#include <cstdio>

int main() {
    int A, B, C;
    if (scanf("%d %d %d", &A, &B, &C) != 3) return 0;
    if (A <= 0) { puts("No!!!"); return 0; }
    bool any = false;
    for (int x = 100; x <= 999; ++x) {
        long long pb = (long long)x * B, pc = (long long)x * C;
        if (pb % A != 0 || pc % A != 0) continue;
        long long y = pb / A, z = pc / A;
        if (y < 100 || y > 999 || z < 100 || z > 999) continue;
        int t[3] = { x, (int)y, (int)z };
        int used = 0;
        bool ok = true;
        for (int i = 0; i < 3 && ok; ++i) {
            int v = t[i];
            for (int d = 0; d < 3; ++d) {
                int dig = v % 10;
                v /= 10;
                if (dig == 0 || (used >> dig & 1)) { ok = false; break; }
                used |= 1 << dig;
            }
        }
        if (!ok) continue;
        printf("%d %d %d\n", t[0], t[1], t[2]);
        any = true;
    }
    if (!any) puts("No!!!");
    return 0;
}
