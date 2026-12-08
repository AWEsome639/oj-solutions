#include <cstdio>

int main(){
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static int s[10005];
    for (int i = 0; i < n; i++) scanf("%d", &s[i]);
    int ways = 0;
    for (int first = 0; first <= 1; first++) {
        static int m[10005];
        m[0] = first;
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            int prev = (i > 0) ? m[i - 1] : 0;
            int need = s[i] - prev - m[i];
            if (need < 0 || need > 1) { ok = false; break; }
            if (i == n - 1) { if (need != 0) ok = false; }
            else m[i + 1] = need;
        }
        if (ok) ways++;
    }
    printf("%d\n", ways);
    return 0;
}
