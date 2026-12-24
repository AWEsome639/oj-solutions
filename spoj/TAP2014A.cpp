#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        int prevV = -1; char prevP = 0;
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            int v; char p;
            scanf("%d %c", &v, &p);
            if (i > 0 && (v == prevV || p == prevP)) ok = false;
            prevV = v; prevP = p;
        }
        puts(ok ? "B" : "M");
    }
    return 0;
}
