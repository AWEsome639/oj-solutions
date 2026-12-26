#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, caseNo = 0;
    string out;
    while (scanf("%d", &n) == 1 && n != 0) {
        caseNo++;
        map<string, int> id;
        char buf[64];
        for (int i = 0; i < n; i++) {
            scanf("%s", buf);
            id[string(buf)] = i;
        }
        int m;
        scanf("%d", &m);
        vector<vector<double> > d(n, vector<double>(n, 0.0));
        for (int i = 0; i < n; i++) d[i][i] = 1.0;
        for (int i = 0; i < m; i++) {
            char s1[64], s2[64];
            double rate;
            scanf("%s %lf %s", s1, &rate, s2);
            int u = id[string(s1)];
            int v = id[string(s2)];
            if (rate > d[u][v]) d[u][v] = rate;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] <= 0) continue;
                for (int j = 0; j < n; j++) {
                    if (d[k][j] <= 0) continue;
                    double cand = d[i][k] * d[k][j];
                    if (cand > d[i][j]) d[i][j] = cand;
                }
            }
        bool arb = false;
        for (int i = 0; i < n; i++) if (d[i][i] > 1.0 + 1e-9) { arb = true; break; }
        out += "Case ";
        out += to_string(caseNo);
        out += arb ? ": Yes\n" : ": No\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
