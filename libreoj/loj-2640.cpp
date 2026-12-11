#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

static const int MAXN = 100005;
static int a[MAXN];
static long long pref[MAXN];
static int tree[1 << 22];

static inline int lowbit(int x) { return x & -x; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    pref[0] = 0;
    for (int i = 1; i <= n; ++i) pref[i] = pref[i - 1] + a[i - 1];
    long long total = pref[n];

    int answer = 0;
    for (int b = 0; b <= 20; ++b) {
        long long half = 1LL << b;
        if (half > total) break;
        int m = (int)(1LL << (b + 1));
        memset(tree, 0, sizeof(int) * (m + 1));
        long long cnt = 0;
        for (int j = 0; j <= n; ++j) {
            if (j > 0) {
                int t = (int)(pref[j] % m);
                int hiA = t - (int)half;
                if (hiA >= 0) {
                    int s = 0;
                    for (int x = hiA + 1; x > 0; x -= lowbit(x)) s += tree[x];
                    cnt += s;
                }
                int loB = t + 1, hiB = t + (int)half;
                if (hiB > m - 1) hiB = m - 1;
                if (loB <= hiB) {
                    int s = 0;
                    for (int x = hiB + 1; x > 0; x -= lowbit(x)) s += tree[x];
                    for (int x = loB; x > 0; x -= lowbit(x)) s -= tree[x];
                    cnt += s;
                }
            }
            int v = (int)(pref[j] % m) + 1;
            for (int x = v; x <= m; x += lowbit(x)) ++tree[x];
        }
        if (cnt & 1LL) answer |= (1 << b);
    }
    printf("%d\n", answer);
    return 0;
}
