#include <cstdio>
using namespace std;
int n, k, a[205], b[205];
int main() {
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= n; i++) scanf("%d", a + i);
    for (int i = 1; i <= k; i++) scanf("%d", b + i);
    for (int i = 1; i < n; i++)
        if (a[i] && a[i + 1] && a[i] >= a[i + 1]) { puts("Yes"); return 0; }
    if (k >= 2) { puts("Yes"); return 0; }
    int pos = -1;
    for (int i = 1; i <= n; i++) if (!a[i]) pos = i;
    int v = b[1];
    if (pos > 1 && a[pos - 1] >= v) { puts("Yes"); return 0; }
    if (pos < n && v >= a[pos + 1]) { puts("Yes"); return 0; }
    puts("No");
    return 0;
}
