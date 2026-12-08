// P5711 Leap year: print 1 if the year is a leap year according to the rule
// used since 1582, otherwise print 0. Ordinary leap: multiple of 4 but not of 100.
// Century leap: must be a multiple of 400. Input year is between 1582 and 2020.
#include <cstdio>
int main() {
    int y;
    if (scanf("%d", &y) != 1) return 0;
    int leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    printf("%d\n", leap ? 1 : 0);
    return 0;
}
