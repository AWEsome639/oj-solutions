// P5729 Handicraft making (laser carving a w * x * h glass cube)
// Each cut evaporates every unit block inside the given axis-aligned box.
// Pure ASCII source. C++14. Sizes are at most 20, so a 3D marker grid fits.
#include <cstdio>

int gone[25][25][25];

int main() {
    int w, x, h, q;
    if (scanf("%d %d %d", &w, &x, &h) != 3) return 0;
    if (scanf("%d", &q) != 1) return 0;
    for (int t = 0; t < q; ++t) {
        int x1, y1, z1, x2, y2, z2;
        scanf("%d %d %d %d %d %d", &x1, &y1, &z1, &x2, &y2, &z2);
        for (int i = x1; i <= x2; ++i)
            for (int j = y1; j <= y2; ++j)
                for (int k = z1; k <= z2; ++k)
                    gone[i][j][k] = 1;
    }
    int left = 0;
    for (int i = 1; i <= w; ++i)
        for (int j = 1; j <= x; ++j)
            for (int k = 1; k <= h; ++k)
                if (!gone[i][j][k]) ++left;
    printf("%d\n", left);
    return 0;
}
