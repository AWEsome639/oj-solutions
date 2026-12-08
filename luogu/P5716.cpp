// P5716 Days in a month: given year y and month m, print how many days that
// month of that year has. February has 29 days in a leap year, otherwise 28.
// Year is between 1583 and 2020, month is between 1 and 12.
#include <cstdio>
int main() {
    int y, m;
    if (scanf("%d %d", &y, &m) != 2) return 0;
    int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    int leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (m == 2 && leap) {
        printf("%d\n", 29);
    } else {
        printf("%d\n", days[m]);
    }
    return 0;
}
