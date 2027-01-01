#include <bits/stdc++.h>
using namespace std;

// DEFKIN2 - Defense of a Kingdom II
// Towers occupy n distinct rows and n distinct columns. A cell is undefended
// only if its row has no tower and its column has no tower, so the largest
// undefended rectangle is (max tower-free row run) * (max tower-free column run).
// The w - n tower-free columns form n + 1 gaps; making all gaps as even as
// possible minimises the maximum one, giving ceil((w-n)/(n+1)).  Rows and
// columns are placed independently, so the two minima multiply.

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long w, h, n;
        scanf("%lld %lld %lld", &w, &h, &n);
        long long freeW = w - n, freeH = h - n, parts = n + 1;
        long long gw = (freeW + parts - 1) / parts;
        long long gh = (freeH + parts - 1) / parts;
        printf("%lld\n", gw * gh);
    }
    return 0;
}
