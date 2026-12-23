#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long c1, c2;
        scanf("%lld %lld", &c1, &c2);
        if ((c1 & 1LL) && (c2 & 1LL)) puts("Ramesh");
        else puts("Suresh");
    }
    return 0;
}
