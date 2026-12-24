#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    if (n % 10 == 0) {
        printf("2\n");
    } else {
        int move = (int)(n % 10);
        printf("1\n%d\n", move);
    }
    return 0;
}
