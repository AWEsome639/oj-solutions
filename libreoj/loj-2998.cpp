#include <bits/stdc++.h>
using namespace std;
static int a[1000005], mx[1000005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i < n; i++) scanf("%d", &a[i]);
    int fl = 0;
    mx[0] = 0;
    for (int i = 1; i < n; i++) {
        mx[i] = max(mx[i - 1], a[i]);
        if (mx[i - 1] + 2 < a[i]) { puts("0"); return 0; }
        if (mx[i - 1] + 2 == a[i]) {
            if (fl) { puts("0"); return 0; }
            fl = i;
        }
    }
    long long ans = 0;
    if (fl) {
        int target = a[fl] - 2;
        for (int i = 0; i < fl; i++) if (mx[i] == target) ans++;
    } else {
        ans = 1;
        for (int i = 1; i < n; i++) ans += mx[i];
    }
    printf("%lld\n", ans);
    return 0;
}
