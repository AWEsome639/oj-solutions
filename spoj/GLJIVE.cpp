#include <bits/stdc++.h>
using namespace std;

int main() {
    int best = 0, sum = 0;
    for (int i = 0; i < 10; i++) {
        int x;
        if (scanf("%d", &x) != 1) break;
        sum += x;
        int d1 = abs(sum - 100);
        int d0 = abs(best - 100);
        if (d1 < d0 || (d1 == d0 && sum > best)) best = sum;
    }
    printf("%d\n", best);
    return 0;
}
