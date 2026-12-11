#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;

int a[500005], f[500005];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    sort(a, a + n);
    int d = 0;
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && a[j] == a[i]) ++j;
        f[d++] = j - i;
        i = j;
    }
    sort(f, f + d, greater<int>());
    long long pref = 0;
    int t = 0;
    do {
        pref += f[t];
        ++t;
    } while (2 * pref < (long long)n + t);
    printf("%d\n", t);
    return 0;
}
