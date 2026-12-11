#include <cstdio>
#include <cstdlib>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long *a = (long long *)malloc(sizeof(long long) * (n + 1));
    int *first = (int *)malloc(sizeof(int) * n);
    for (int i = 0; i < n; ++i) first[i] = -1;
    first[0] = 0;
    long long rem = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        a[i] = x;
        rem = (rem + x % n + n) % n;
        if (first[rem] >= 0) {
            for (int k = first[rem]; k <= i; ++k) printf("%d %lld\n", k + 1, a[k]);
            return 0;
        }
        first[rem] = i + 1;
    }
    /* the pigeonhole argument guarantees we never arrive here */
    printf("%d %lld\n", 1, a[0]);
    return 0;
}
