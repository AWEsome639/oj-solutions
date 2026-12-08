// P1698 Out of Place B：恰好一头牛站错位置 ⇒ 排序后与原序列比较，
// 记「位置不同的个数」k，最少交换数 = k − 1（这些位置构成一个环）
#include <cstdio>
#include <algorithm>
using namespace std;
static long long a[105], s[105];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) { scanf("%lld", &a[i]); s[i] = a[i]; }
    sort(s, s + n);
    int k = 0;
    for (int i = 0; i < n; ++i) if (a[i] != s[i]) ++k;
    printf("%d\n", k > 0 ? k - 1 : 0);
    return 0;
}
