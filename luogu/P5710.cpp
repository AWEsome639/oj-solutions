// P5710 Number properties: property 1 is "x is even", property 2 is "4 < x <= 12".
// Print four flags in order: both properties, at least one, exactly one, neither.
// Each flag is 1 for yes and 0 for no, separated by single spaces.
#include <cstdio>
int main() {
    int x;
    if (scanf("%d", &x) != 1) return 0;
    int p1 = (x % 2 == 0) ? 1 : 0;
    int p2 = (x > 4 && x <= 12) ? 1 : 0;
    printf("%d %d %d %d\n", p1 && p2, p1 || p2, p1 != p2, !p1 && !p2);
    return 0;
}
