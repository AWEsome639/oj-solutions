#include <bits/stdc++.h>
using namespace std;
static vector<int> memo(100001, -1);
static int solveF(int x) {
    if (x <= 2) return x;
    if (memo[x] != -1) return memo[x];
    int a = (int)sqrt((double)x);
    while (1LL * a * a > x) --a;
    for (; a >= 2; --a) {
        if (x % a == 0) return memo[x] = solveF(a) + solveF(x / a);
    }
    return memo[x] = 0;
}
int main() {
    int x;
    if (scanf("%d", &x) != 1) return 0;
    printf("%d\n", solveF(x));
    return 0;
}
