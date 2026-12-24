#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, R;
    if (scanf("%d %d", &N, &R) != 2) return 0;
    if (N >= 10) printf("%d\n", R);
    else printf("%d\n", R + 100 * (10 - N));
    return 0;
}
