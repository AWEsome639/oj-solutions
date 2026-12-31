#include <cstdio>
#include <cmath>
int main(){
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--){
        int n; double c;
        scanf("%d %lf", &n, &c);
        double val = (c * (n - 1) + 4.0 * (9 - n)) / 8.0;
        long cents = (long)floor(val * 100.0 + 0.5 + 1e-9);
        if (cents < 0) cents = 0;
        printf("%ld.%02ld\n", cents / 100, cents % 100);
    }
    return 0;
}
