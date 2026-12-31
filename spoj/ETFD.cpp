#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static const int MAXN = 1000000;
static int phi[MAXN + 1];
static int dep[MAXN + 1];
static vector<int> bkt[22];
int main() {
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int i = 2; i <= MAXN; ++i)
        if (phi[i] == i)
            for (int j = i; j <= MAXN; j += i) phi[j] -= phi[j] / i;
    phi[1] = 1;
    dep[1] = 0;
    bkt[0].push_back(1);
    for (int x = 2; x <= MAXN; ++x) {
        int d = dep[phi[x]] + 1;
        dep[x] = d;
        if (d < 22) bkt[d].push_back(x);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int m, n, k;
        if (scanf("%d %d %d", &m, &n, &k) != 3) break;
        long long c = 0;
        if (k >= 0 && k < 22) {
            vector<int>& b = bkt[k];
            c = (long long)(upper_bound(b.begin(), b.end(), n) - lower_bound(b.begin(), b.end(), m));
        }
        printf("%lld\n", c);
    }
    return 0;
}
