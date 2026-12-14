#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> p(n), q(n);
    for (int i = 0; i < n; i++) scanf("%d", &p[i]);
    for (int i = 0; i < n; i++) scanf("%d", &q[i]);

    vector<double> F(n + 1, 0), G(n + 1, 0), H(n + 1, 0);
    // F: normal turn (may challenge), G: extra turn no challenge, H: first of double turn
    for (int k = n - 1; k >= 0; k--) {
        double gf = 0, gg = 0, hh = 0;
        for (int x = 1; x <= p[k]; x++) {
            int k2 = k + x;
            if (k2 > n) break;
            if (k2 == n) {
                gf = 1.0; gg = 1.0; hh = 1.0;
                continue;
            }
            gg = max(gg, 1.0 - F[k2]);
            hh = max(hh, F[k2]);
            double base = 1.0 - F[k2];
            double best = base;
            if (x < p[k]) {
                int a = p[k] - x;
                int b = q[k] + q[k2];
                int B = b + 1;
                double total = (double)a * B;
                int eq = min(a, b);
                int gt;
                if (a <= B) gt = a * (a + 1) / 2;
                else gt = B * (B + 1) / 2 + B * (a - B);
                int lt = (int)total - eq - gt;
                double Ps = gt / total, Pt = eq / total, Pf = lt / total;
                double chal = Ps * G[k2] + Pt * (1.0 - F[k2]) + Pf * (1.0 - H[k2]);
                best = max(best, chal);
            }
            gf = max(gf, best);
        }
        F[k] = gf; G[k] = gg; H[k] = hh;
    }

    printf("%.15f\n", F[0]);
    return 0;
}
// Time: O(n * max(p_i)), Memory: O(n)
