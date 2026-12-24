#include <bits/stdc++.h>
using namespace std;
int main() {
    long long H, A;
    if (scanf("%lld %lld", &H, &A) != 2) return 0;
    printf("%lld\n", (H + A - 1) / A);
    return 0;
}
