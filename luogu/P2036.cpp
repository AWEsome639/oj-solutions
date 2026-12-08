#include <cstdio>
#include <climits>
int n;
long long s[15], b[15];
long long best = LLONG_MAX;
void dfs(int i, long long ps, long long sb, bool used) {
    if (i == n) {
        if (used) {
            long long d = ps > sb ? ps - sb : sb - ps;
            if (d < best) best = d;
        }
        return;
    }
    dfs(i + 1, ps, sb, used);
    dfs(i + 1, ps * s[i], sb + b[i], true);
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%lld %lld", &s[i], &b[i]);
    dfs(0, 1, 0, false);
    printf("%lld\n", best);
    return 0;
}
