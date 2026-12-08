// P5712 Apples: build the English sentence "Today, I ate x apple(s)."
// One apple (or none) keeps the singular word apple, more than one takes the s.
// Input is a natural number x with 0 <= x <= 100.
#include <cstdio>
int main() {
    int x;
    if (scanf("%d", &x) != 1) return 0;
    printf("Today, I ate %d apple%s.\n", x, x > 1 ? "s" : "");
    return 0;
}
