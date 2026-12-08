// P5715 Sort three numbers: read three integers and print them ascending,
// separated by single spaces. Values are between 0 and 100 inclusive.
// A simple compare and swap keeps the code short and clearly correct.
#include <cstdio>
int main() {
    int a, b, c;
    if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
    if (a > b) { int t = a; a = b; b = t; }
    if (b > c) { int t = b; b = c; c = t; }
    if (a > b) { int t = a; a = b; b = t; }
    printf("%d %d %d\n", a, b, c);
    return 0;
}
