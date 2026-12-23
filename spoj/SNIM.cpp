#include <bits/stdc++.h>
using namespace std;
int main() {
    int u;
    if (scanf("%d", &u) != 1) return 0;
    while (u--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        int g = 0;
        int targetParity = n & 1;
        for (int i = 0; i < n; ++i) {
            int d = a[i] - (i ? a[i - 1] : 0);
            if (((i + 1) & 1) == targetParity) g ^= d;
        }
        puts(g ? "TAK" : "NIE");
    }
    return 0;
}
