#include <cstdio>

int main() {
    int a, b, c;
    if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
    /* score = a * 20% + b * 30% + c * 50%, all inputs are multiples of 10 */
    printf("%d\n", (a * 20 + b * 30 + c * 50) / 100);
    return 0;
}
