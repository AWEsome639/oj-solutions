#include <bits/stdc++.h>
using namespace std;

int n;
long long a[55];

long long dfs(int x, long long k) {
    if (x == 0) return 0;
    if (a[x] >= k) return dfs(x - 1, k);
    long long need = k - a[x];
    return dfs(x - 1, k + need) + need;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
        printf("%lld\n", dfs(n, 1) + 1);
    }
    return 0;
}
// Time: O(n), Memory: O(n)
