#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int M, N;
        scanf("%d %d", &M, &N);
        if (M == 0 || N == 0) {
            printf("0\n");
        } else {
            int ans = 1 + (M / 2) + (N / 2);
            printf("%d\n", ans);
        }
    }
    return 0;
}
