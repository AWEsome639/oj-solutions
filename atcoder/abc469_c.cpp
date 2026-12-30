#include <cstdio>
#include <vector>
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char s[800005];
    if (scanf("%s", s) != 1) return 0;
    std::vector<int> posX(1, 0);
    for (int i = 1; i <= n; i++) if (s[i - 1] == 'x') posX.push_back(i);
    int total = (int)posX.size() - 1;
    std::vector<int> out(n + 1);
    for (int k = 1; k <= n; k++) out[k] = (k <= total) ? posX[k] : n;
    for (int k = 1; k <= n; k++) printf("%d\n", out[k]);
    return 0;
}
