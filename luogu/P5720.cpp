// Luogu P5720 - One chi of stick.
// Day 1 has length a; every following day the length is halved and floored.
// Print the number of the first day whose length equals 1. a <= 1e9.
#include <cstdio>

int main() {
    long long a = 0;
    if (scanf("%lld", &a) != 1) return 0;
    long long days = 1;
    while (a > 1) {
        a /= 2;
        ++days;
    }
    printf("%lld\n", days);
    return 0;
}
