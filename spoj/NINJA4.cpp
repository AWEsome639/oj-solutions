#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N;
        scanf("%d", &N);
        int m = N / 4;
        int r = N % 4;
        int x = -2 * m;
        int y = -2 * m;
        if (r >= 1) x += 4 * m + 1;
        if (r >= 2) y += 4 * m + 2;
        if (r >= 3) x -= 4 * m + 3;
        printf("%d %d\n", x, y);
    }
    return 0;
}
