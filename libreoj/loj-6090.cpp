#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<int> a(n), b(k);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < k; ++i) scanf("%d", &b[i]);

    /* with at least two free positions we can always create a descent */
    if (k >= 2) { puts("Yes"); return 0; }

    for (int i = 0; i < n; ++i)
        if (a[i] == 0) a[i] = b[0];

    bool inc = true;
    for (int i = 0; i + 1 < n; ++i)
        if (a[i] >= a[i + 1]) { inc = false; break; }

    puts(inc ? "No" : "Yes");
    return 0;
}
