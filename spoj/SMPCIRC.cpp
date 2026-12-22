#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int x1, y1, r1, x2, y2, r2;
        scanf("%d%d%d%d%d%d", &x1, &y1, &r1, &x2, &y2, &r2);
        int dx = x1 - x2, dy = y1 - y2;
        long long d2 = 1LL * dx * dx + 1LL * dy * dy;
        int big = max(r1, r2), small = min(r1, r2);
        long long sub = big - small;
        long long E = sub * sub;
        long long I = (sub > 0) ? (sub * sub) : 0;
        if (d2 < E) {
            printf("I\n");
        } else if (d2 == E) {
            printf("E\n");
        } else {
            printf("O\n");
        }
    }
    return 0;
}