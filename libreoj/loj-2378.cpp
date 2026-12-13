#include <bits/stdc++.h>
using namespace std;

int main() {
    int nA, nB;
    scanf("%d %d", &nA, &nB);
    int p;
    scanf("%d", &p);
    vector<int> tA(p), tB(p), kA(p), kB(p);
    for (int i = 0; i < p; i++) {
        scanf("%d %d %d %d", &tA[i], &tB[i], &kA[i], &kB[i]);
    }

    auto sq = [](int a, int s) {
        if (a == 0) return 0;
        int q = a / s, r = a % s;
        return r * (q + 1) * (q + 1) + (s - r) * q * q;
    };

    vector<vector<vector<int>>> cost(p, vector<vector<int>>(nA + 1, vector<int>(nB + 1, 0)));
    for (int i = 0; i < p; i++) {
        for (int a = 0; a <= nA; a++) {
            for (int b = 0; b <= nB; b++) {
                if (a == 0 && b == 0) { cost[i][a][b] = 0; continue; }
                int best = INT_MAX;
                int smax = (a == 0 ? 0 : a);
                int tmax = (b == 0 ? 0 : b);
                int smin = (a == 0 ? 0 : 1);
                int tmin = (b == 0 ? 0 : 1);
                for (int s = smin; s <= smax; s++) {
                    for (int t = tmin; t <= tmax; t++) {
                        if (abs(s - t) > 1) continue;
                        int c = s * tA[i] + t * tB[i];
                        if (s > 0) c += kA[i] * sq(a, s);
                        if (t > 0) c += kB[i] * sq(b, t);
                        best = min(best, c);
                    }
                }
                cost[i][a][b] = best;
            }
        }
    }

    const int INF = 2000000000;
    vector<vector<int>> prev(nA + 1, vector<int>(nB + 1, INF));
    prev[0][0] = 0;

    for (int i = 0; i < p; i++) {
        vector<vector<int>> cur(nA + 1, vector<int>(nB + 1, INF));
        for (int a = 0; a <= nA; a++) {
            for (int b = 0; b <= nB; b++) {
                int best = INF;
                for (int x = 0; x <= a; x++) {
                    for (int y = 0; y <= b; y++) {
                        int c = cost[i][x][y];
                        if (c >= best) continue;
                        int v = max(prev[a - x][b - y], c);
                        if (v < best) best = v;
                    }
                }
                cur[a][b] = best;
            }
        }
        prev.swap(cur);
    }

    printf("%d\n", prev[nA][nB]);
    return 0;
}
// Time: O(p * nA^2 * nB^2), Memory: O(nA * nB)
