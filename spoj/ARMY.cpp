#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int NG, NM;
        scanf("%d %d", &NG, &NM);
        long long maxG = 0, maxM = 0, x;
        for (int i = 0; i < NG; ++i) { scanf("%lld", &x); if (x > maxG) maxG = x; }
        for (int i = 0; i < NM; ++i) { scanf("%lld", &x); if (x > maxM) maxM = x; }
        puts(maxG >= maxM ? "Godzilla" : "MechaGodzilla");
    }
    return 0;
}
