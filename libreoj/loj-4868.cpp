#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int a[MAXN];
long long P[MAXN];
long long suff[2][MAXN];
int firstBadB[2][MAXN];

bool hasParity(int lo, int hi, int p) {
    if (lo > hi) return false;
    if ((lo & 1) != p) lo++;
    return lo <= hi;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int L = -1, R = -1;
        for (int i = 1; i <= n; i++) {
            scanf("%d", &a[i]);
            if (a[i] > 0) {
                if (L == -1) L = i;
                R = i;
            }
        }
        bool ok = true;
        for (int i = L; i <= R; i++) if (a[i] == 0) ok = false;

        P[0] = 0;
        for (int i = 1; i <= n; i++) P[i] = 2LL * a[i] - P[i - 1];

        // suffix minima over edge range [L, R-1], by parity
        suff[0][n + 1] = suff[1][n + 1] = LLONG_MAX;
        for (int i = n; i >= 1; i--) {
            suff[0][i] = suff[0][i + 1];
            suff[1][i] = suff[1][i + 1];
            if (i >= L && i <= R - 1) suff[i & 1][i] = min(suff[i & 1][i], P[i]);
        }

        bool found = false;

        // Case A: start = end = h
        if (ok && llabs(P[n]) == 2) {
            long long leftMin = LLONG_MAX;
            for (int h = 1; h <= n && !found; h++) {
                if (h - 1 >= L && h - 1 <= R - 1) leftMin = min(leftMin, P[h - 1]);
                bool even = ((n - h) % 2 == 0);
                if (even != (P[n] == 2)) continue;
                if (h - 1 >= L && leftMin <= 0) continue;
                if (h <= R - 1) {
                    if (suff[h & 1][h] <= 2) continue;
                    if (suff[1 - (h & 1)][h] <= -2) continue;
                }
                found = true;
            }
        }

        // Case B: s < t
        if (!found && ok) {
            for (int p = 0; p < 2; p++) firstBadB[p][n + 1] = n + 1;
            for (int i = n; i >= 1; i--) {
                for (int p = 0; p < 2; p++) {
                    bool bad = false;
                    if (i >= L && i <= R - 1) {
                        if ((i & 1) == p) bad = (P[i] < 1);
                        else bad = (P[i] < -1);
                    }
                    firstBadB[p][i] = bad ? i : firstBadB[p][i + 1];
                }
            }
            int lastBadC[2] = {0, 0};
            int lastBadC_opp = 0;
            int idx0 = n + 1;
            for (int i = L; i <= R - 1; i++) {
                for (int p = 0; p < 2; p++) {
                    bool bad;
                    if ((i & 1) == p) bad = (P[i] < 2);
                    else bad = (P[i] < -2);
                    if (bad) lastBadC[p] = i;
                }
                if (P[i] < 0) lastBadC_opp = i;
                if (P[i] < 0 && idx0 == n + 1) idx0 = i;
            }

            for (int s = 1; s <= n && !found; s++) {
                if (s > idx0) continue;
                int fb = firstBadB[s & 1][s];
                if (P[n] == 0) {
                    int lo = max(s + 1, lastBadC_opp + 1);
                    int hi = fb;
                    if (hasParity(lo, hi, 1 - (s & 1))) found = true;
                }
                if (!found && llabs(P[n]) == 2) {
                    bool even = ((n - s) % 2 == 0);
                    if (even != (P[n] == 2)) continue;
                    int lo = max(s + 1, lastBadC[s & 1] + 1);
                    int hi = fb;
                    if (hasParity(lo, hi, s & 1)) found = true;
                }
            }
        }

        printf(found ? "TAK\n" : "NIE\n");
    }
    return 0;
}
// Time: O(n), Memory: O(n)
