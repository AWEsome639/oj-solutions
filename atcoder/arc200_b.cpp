#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static int digs(ull x) { int d = 0; while (x) { d++; x /= 10; } return d ? d : 1; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<ull> p2(64); p2[0] = 1;
    for (int i = 1; i < 64; i++) p2[i] = p2[i - 1] * 2;
    vector<ull> p10(19); p10[0] = 1;
    for (int i = 1; i < 19; i++) p10[i] = p10[i - 1] * 10;
    while (T--) {
        int A1, A2, A3;
        scanf("%d %d %d", &A1, &A2, &A3);
        ull ax = 0, bx = 0; bool found = false;
        for (int sw = 0; sw < 2 && !found; sw++) {
            int d1 = sw ? A2 : A1, d2 = sw ? A1 : A2;
            for (int a = 0; a < 60 && !found; a++) {
                ull x1 = p2[a];
                if (digs(x1) > d1) break;
                if (digs(x1) != d1) continue;
                for (int b = 0; b < 60 && !found; b++) {
                    ull pb = p2[b];
                    if (digs(pb) > 20) break;
                    int M = max(a, b);
                    if (M >= 60) continue;
                    ull pm = p2[M];
                    /* q must satisfy: 10^(d2-1) <= pb*q <= 10^d2 - 1
                                     and 10^(A3-1) <= pm*q <= 10^A3 - 1 */
                    ull lo = 1, hi = ~0ULL;
                    lo = max(lo, (p10[d2 - 1] + pb - 1) / pb);
                    ull h2 = (p10[d2] - 1) / pb;
                    ull l3 = (p10[A3 - 1] + pm - 1) / pm;
                    ull h3 = (p10[A3] - 1) / pm;
                    hi = min(h2, h3);
                    lo = max(lo, l3);
                    if (hi == ~0ULL || lo > hi) continue;
                    ull q = lo;
                    if (q % 2 == 0) q++;
                    if (q > hi) continue;
                    ull x2 = pb * q, l = pm * q;
                    if (digs(x1) == d1 && digs(x2) == d2 && digs(l) == A3) {
                        if (sw) { ax = x2; bx = x1; } else { ax = x1; bx = x2; }
                        found = true;
                    }
                }
            }
        }
        if (!found) { printf("No\n"); }
        else { printf("Yes\n%llu %llu\n", ax, bx); }
    }
    return 0;
}
