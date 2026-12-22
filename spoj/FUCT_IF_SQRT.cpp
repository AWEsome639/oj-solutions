#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        if (n < 0) {
            printf("invalid\n");
            continue;
        }
        int sr = (int)(sqrt(n) + 1e-8);
        if (1LL * sr * sr == n) {
            printf("%d\n", sr);
        } else {
            double res = sqrt(n);
            printf("%.6f\n", res);
        }
    }
    return 0;
}