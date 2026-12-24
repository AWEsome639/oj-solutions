#include <bits/stdc++.h>
using namespace std;
int main() {
    static int dist[64][64];
    const int dr[8] = {1,1,-1,-1,2,2,-2,-2};
    const int dc[8] = {2,-2,2,-2,1,-1,1,-1};
    for (int s = 0; s < 64; ++s) {
        for (int t = 0; t < 64; ++t) dist[s][t] = -1;
        int q[64], qh = 0, qt = 0;
        dist[s][s] = 0;
        q[qt++] = s;
        while (qh < qt) {
            int v = q[qh++];
            int r = v / 8, c = v % 8;
            for (int k = 0; k < 8; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= 8 || nc < 0 || nc >= 8) continue;
                int u = nr * 8 + nc;
                if (dist[s][u] == -1) { dist[s][u] = dist[s][v] + 1; q[qt++] = u; }
            }
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        char a[8], b[8];
        scanf("%s %s", a, b);
        int s = (a[0] - 'a') * 8 + (a[1] - '1');
        int t = (b[0] - 'a') * 8 + (b[1] - '1');
        out += to_string(dist[s][t]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
