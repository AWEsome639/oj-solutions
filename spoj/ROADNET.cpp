#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    static int d[205][205];
    string out;
    for (int tc = 1; tc <= t; tc++) {
        int n;
        scanf("%d", &n);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                scanf("%d", &d[i][j]);
        if (tc > 1) out.push_back('\n');
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                bool neigh = true;
                for (int k = 1; k <= n; k++) {
                    if (k == i || k == j) continue;
                    if (d[i][k] + d[k][j] == d[i][j]) { neigh = false; break; }
                }
                if (neigh) {
                    out += to_string(i);
                    out.push_back(' ');
                    out += to_string(j);
                    out.push_back('\n');
                }
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
