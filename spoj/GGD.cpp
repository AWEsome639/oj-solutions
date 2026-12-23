#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int cs = 1; cs <= T; ++cs) {
        int N;
        scanf("%d", &N);
        if (N == 3) printf("Case %d: 2 3\n", cs);
        else {
            int g = N / 2;
            printf("Case %d: %d %d\n", cs, g, 2 * g);
        }
    }
    return 0;
}
