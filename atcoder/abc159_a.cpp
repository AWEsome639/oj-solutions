#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, M;
    if (scanf("%lld %lld", &N, &M) != 2) return 0;
    printf("%lld\n", N * (N - 1) / 2 + M * (M - 1) / 2);
    return 0;
}
