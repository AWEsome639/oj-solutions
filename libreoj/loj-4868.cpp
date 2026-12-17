#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int a[MAXN];
long long P[MAXN];
int nxt[2][MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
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
        if (!ok) { printf("NIE\n"); continue; }

        P[0] = 0;
        for (int i = 1; i <= n; i++) P[i] = 2LL * a[i] - P[i - 1];

        long long Pn = P[n];
        if (Pn != 0 && Pn != 2 && Pn != -2) { printf("NIE\n"); continue; }

        // firstBad2: first i in [L, R-1] with P[i] < 2 (else R)
        int firstBad2 = R;
        for (int i = L; i <= R - 1; i++) {
            if (P[i] < 2) { firstBad2 = i; break; }
        }

        if (L == R) {
            printf(a[L] == 1 ? "TAK\n" : "NIE\n");
            continue;
        }

        bool found = false;
        if (Pn == 0) {
            int lastBad2 = L - 1;
            for (int i = L; i <= R - 1; i++) if (P[i] < 2) lastBad2 = i;
            for (int q = 0; q < 2; q++) {
                nxt[q][R] = R;
                for (int i = R - 1; i >= L; i--) {
                    bool bad = ((i & 1) == q) ? (P[i] < 2) : (P[i] < 0);
                    nxt[q][i] = bad ? i : nxt[q][i + 1];
                }
            }
            int maxS = min(R - 1, firstBad2);
            for (int s = L; s <= maxS && !found; s++) {
                int q = s & 1;
                int lo = max(s + 1, lastBad2 + 1);
                int hi = min(R, nxt[q][s]);
                int want = 1 - q;
                if (lo <= hi) {
                    int t = ((lo & 1) == want) ? lo : lo + 1;
                    if (t <= hi) found = true;
                }
            }
        } else {
            int p = (Pn == 2) ? (n & 1) : ((n & 1) ^ 1);
            int lastBad3 = L - 1;
            for (int i = L; i <= R - 1; i++) {
                bool bad = ((i & 1) == p) ? (P[i] < 4) : (P[i] < 0);
                if (bad) lastBad3 = i;
            }
            nxt[p][R] = R;
            for (int i = R - 1; i >= L; i--) {
                bool bad = ((i & 1) == p) ? (P[i] < 2) : (P[i] < 0);
                nxt[p][i] = bad ? i : nxt[p][i + 1];
            }
            int maxS = min(R, firstBad2);
            for (int s = L; s <= maxS && !found; s++) {
                if ((s & 1) != p) continue;
                int lo = max(s, lastBad3 + 1);
                int hi = min(R, nxt[p][s]);
                if (lo <= hi) {
                    int t = ((lo & 1) == p) ? lo : lo + 1;
                    if (t <= hi) found = true;
                }
            }
        }
        printf(found ? "TAK\n" : "NIE\n");
    }
    return 0;
}
// Time: O(n), Memory: O(n)
