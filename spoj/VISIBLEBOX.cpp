#include <cstdio>
#include <algorithm>
using namespace std;
int a[200005];
int main(){
    int T; if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++){
        int n; scanf("%d", &n);
        for (int i = 0; i < n; i++) scanf("%d", &a[i]);
        sort(a, a + n);
        int cnt = 0, p = 0;
        for (int q = 0; q < n; q++){
            if (a[q] >= 2 * a[p]){ cnt++; p++; }
        }
        printf("Case %d: %d\n", tc, n - cnt);
    }
    return 0;
}
