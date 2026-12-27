#include <bits/stdc++.h>
using namespace std;

// k <= 100 and n <= 50000: simply apply std::next_permutation k times (cyclic wrap built in)
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, k;
        scanf("%d %d", &n, &k);
        vector<int> a(n);
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        while (k--) next_permutation(a.begin(), a.end());
        for (int i = 0; i < n; ++i) {
            if (i) putchar(' ');
            printf("%d", a[i]);
        }
        putchar('\n');
    }
    return 0;
}
