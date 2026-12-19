#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int first[7];
    for (int i = 0; i < 7; i++) first[i] = -1;
    first[0] = 0;                   /* empty prefix sum, residue 0 */

    long long sum = 0;
    int ans = 0;

    for (int i = 1; i <= n; i++) {
        int x;
        if (scanf("%d", &x) != 1) break;   /* defensive: stop on bad input */
        sum = (sum + x) % 7;
        int r = (int)sum;
        if (first[r] == -1) {
            first[r] = i;                  /* remember earliest index */
        } else {
            int len = i - first[r];        /* valid segment length */
            if (len > ans) ans = len;
        }
    }

    printf("%d\n", ans);
    return 0;
}
