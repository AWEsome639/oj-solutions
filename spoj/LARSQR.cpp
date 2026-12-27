#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long d;
        scanf("%lld", &d);
        long long area_int = d * d / 2;
        if ((d * d) % 2 == 0) {
            printf("%lld.00\n", area_int);
        } else {
            printf("%lld.50\n", area_int);
        }
    }
    return 0;
}
