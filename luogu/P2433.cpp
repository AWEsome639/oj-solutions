// P2433 Primary school math, N sub-problems in one: input T picks branch 1..14.
// Every branch prints the answer of one little arithmetic story problem.
// Plain ASCII source only, because the Luogu web submit mangles UTF-8 comments.
#include <cstdio>
#include <cmath>
#include <iostream>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (T == 1) {
        printf("I love Luogu!\n");
    } else if (T == 2) {
        printf("%d %d\n", 2 + 4, 10 - 2 - 4);
    } else if (T == 3) {
        printf("%d\n%d\n%d\n", 14 / 4, 14 / 4 * 4, 14 - 14 / 4 * 4);
    } else if (T == 4) {
        printf("%.6g\n", 500.0 / 3.0);
    } else if (T == 5) {
        printf("%d\n", (260 + 220) / (12 + 20));
    } else if (T == 6) {
        cout << sqrt(9.0 * 9.0 + 6.0 * 6.0) << endl;
    } else if (T == 7) {
        printf("%d\n%d\n%d\n", 100 + 10, 100 + 10 - 20, 0);
    } else if (T == 8) {
        double pi = 3.141593, r = 5.0;
        cout << 2 * pi * r << endl;
        cout << pi * r * r << endl;
        cout << 4.0 / 3.0 * pi * r * r * r << endl;
    } else if (T == 9) {
        printf("%d\n", 22);
    } else if (T == 10) {
        printf("%d\n", 9);
    } else if (T == 11) {
        cout << 100.0 / 3.0 << endl;
    } else if (T == 12) {
        printf("%d\n%c\n", 13, 'A' + 17);
    } else if (T == 13) {
        double pi = 3.141593;
        double v = 4.0 / 3.0 * pi * (4.0 * 4.0 * 4.0 + 10.0 * 10.0 * 10.0);
        int e = (int)cbrt(v);
        while (1.0 * (e + 1) * (e + 1) * (e + 1) <= v) e++;
        while (e > 0 && 1.0 * e * e * e > v) e--;
        printf("%d\n", e);
    } else if (T == 14) {
        printf("%d\n", 50);
    }
    return 0;
}
