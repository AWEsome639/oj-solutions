#include <bits/stdc++.h>
using namespace std;

/* Chicken McNugget theorem: the largest value not representable as
   a*x + b*y (a,b coprime) is a*b - a - b. */

int main() {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 1 + 1) return 0;
    printf("%lld\n", a * b - a - b);
    return 0;
}
