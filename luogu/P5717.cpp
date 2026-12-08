// P5717 Triangle classification: three segment lengths, decide the triangle type.
// Print Not triangle when a + b <= c for a <= b <= c. Otherwise compare a*a + b*b
// with c*c to get Right, Acute or Obtuse, then Isosceles and Equilateral, in order.
#include <cstdio>
int main() {
    int a, b, c;
    if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
    int t;
    if (a > b) { t = a; a = b; b = t; }
    if (b > c) { t = b; b = c; c = t; }
    if (a > b) { t = a; a = b; b = t; }
    if (a + b <= c) {
        printf("Not triangle\n");
        return 0;
    }
    long long x = 1LL * a * a + 1LL * b * b;
    long long y = 1LL * c * c;
    if (x == y) {
        printf("Right triangle\n");
    } else if (x > y) {
        printf("Acute triangle\n");
    } else {
        printf("Obtuse triangle\n");
    }
    if (a == b || b == c || a == c) {
        printf("Isosceles triangle\n");
    }
    if (a == b && b == c) {
        printf("Equilateral triangle\n");
    }
    return 0;
}
