#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        long long N, M;
        scanf("%lld %lld", &N, &M);

        // Peel full spiral layers until one side has at most 2 cells left.
        long long k = min((N - 1) / 2, (M - 1) / 2);
        long long n = N - 2 * k;
        long long m = M - 2 * k;

        char ans;
        if (n == 1) {
            ans = 'R';          // single row, walk right
        } else if (m == 1) {
            ans = 'D';          // single column, walk down
        } else if (n == 2) {
            ans = 'L';          // two rows, finish on bottom row going left
        } else {
            ans = 'U';          // two cols with >=3 rows, finish going up
        }

        printf("%c\n", ans);
    }

    return 0;
}
