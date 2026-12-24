#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        int S;
        scanf("%d", &S);
        int xr = 0;
        for (int i = 1; i <= S; ++i) {
            int c;
            scanf("%d", &c);
            if (c & 1) xr ^= i;
        }
        puts(xr ? "Tom Wins" : "Hanks Wins");
    }
    return 0;
}
