#include <cstdio>
#include <algorithm>
using namespace std;

int a[2005];

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    sort(a, a + n);
    int ans = 0;
    for (int i = n - 1; i >= 0; ) {
        int j = i;
        while (j >= 0 && a[j] == a[i]) --j;
        ans += i - j;
        if (ans >= k) break;
        i = j;
    }
    printf("%d\n", ans);
    return 0;
}
