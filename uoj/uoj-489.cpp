#include <cstdio>
#include <vector>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<char> s(n + 2, 0);
    scanf("%s", s.data() + 1);
    std::vector<int> fa(n + 2, 0), top(n + 2, 0), pre(n + 2, 0);
    std::vector<long long> f(n + 2, 0), k(n + 2, 0);
    for (int i = 2; i <= n; ++i) scanf("%d", &fa[i]);

    long long ans = 0;
    for (int v = 1; v <= n; ++v) {
        int p = fa[v];
        if (s[v] == '(') {
            pre[v] = top[p];
            top[v] = v;
            f[v] = 0;
        } else {
            int t = top[p];
            if (t != 0) {
                top[v] = pre[t];
                f[v] = f[fa[t]] + 1;
            } else {
                top[v] = 0;
                f[v] = 0;
            }
        }
        k[v] = k[p] + f[v];
        ans ^= (long long)v * k[v];
    }
    printf("%lld\n", ans);
    return 0;
}
