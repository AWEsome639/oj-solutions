#include <bits/stdc++.h>
using namespace std;

// CTSC2001 Clever Students
// ---- why the original TLEd ----
// the subtraction chain can be O(M) long: e.g. (M,1,M-1) lowers the max by only 2 per two steps,
// so one test case is O(M) candidates * O(M) steps = O(M^2) ~ 9e8 steps at M=3e4.
// ---- fix ----
// let nw be the chain length (= states = steps+1). Each backward step adds 1..3 to the round,
// hence nw <= r <= 3*nw. Since we need r == N (N<500):
//   (1) nw > N => r > N => dead candidate (stop after N steps instead of O(M))
//   (2) nw < N/3 => r < N => dead candidate (nw computed in O(log M) by division)
// together they bring one test case from O(M^2) down to O(M log M).
// also: guessRound uses a fixed stack array (the original built a vector<int> per call),
//     and x ascending already yields (A,B) order, so no sort; one pass collects then prints.

// chain length nw (O(log M) divisions); returns limit+1 early when it exceeds limit
static int chainLen(long long X, long long Y, int limit) {
    if (X < Y) { long long t = X; X = Y; Y = t; }
    long long cnt = 0;                    // number of subtraction steps
    while (X != Y) {
        long long k = X / Y;
        if (X % Y == 0) { cnt += k - 1; break; }
        cnt += k;
        if (cnt > limit) return limit + 1;
        long long r = X % Y; X = Y; Y = r;
    }
    return (int)(cnt + 1);
}

static int wpos[512];

static int guessRound(int a, int b, int c, int limit) {
    int t[3]; t[0] = a; t[1] = b; t[2] = c;
    int nw = 0;
    for (;;) {
        int mx = 0;
        if (t[1] > t[mx]) mx = 1;
        if (t[2] > t[mx]) mx = 2;
        int o1 = mx + 1 == 3 ? 0 : mx + 1;
        int o2 = mx + 2 >= 3 ? mx - 1 : mx + 2;
        wpos[nw++] = mx;
        if (nw > limit) return -1;
        if (t[o1] == t[o2]) break;
        int d = t[o1] - t[o2];
        if (d < 0) d = -d;
        t[mx] = d;
    }
    int r = wpos[nw - 1] + 1;
    for (int i = nw - 2; i >= 0; i--) {
        int p = wpos[i];
        r++;
        while ((r - 1) % 3 != p) r++;
    }
    return r;
}

int main() {
    static char outbuf[1 << 22];
    setvbuf(stdout, outbuf, _IOFBF, sizeof(outbuf));
    static int buf[30005][3];
    int N, M;
    while (scanf("%d %d", &N, &M) == 2) {
        if (N == -1 && M == -1) break;
        int win = (N - 1) % 3;
        if (win < 0) win += 3;
        int cnt = 0;
        for (int x = 1; x < M; x++) {
            int y = M - x;
            // chain length depends only on the two non-max values, not on placement
            int nw = chainLen(y, x, N);
            if (nw > N) continue;            // r >= nw > N
            if (3 * nw < N) continue;        // r <= 3*nw < N
            int t0, t1, t2;
            if (win == 0) { t0 = M; t1 = x; t2 = y; }
            else if (win == 1) { t0 = x; t1 = M; t2 = y; }
            else { t0 = x; t1 = y; t2 = M; }
            if (guessRound(t0, t1, t2, N) == N) {
                buf[cnt][0] = t0; buf[cnt][1] = t1; buf[cnt][2] = t2; cnt++;
            }
        }
        printf("%d\n", cnt);
        for (int i = 0; i < cnt; i++) printf("%d %d %d\n", buf[i][0], buf[i][1], buf[i][2]);
    }
    return 0;
}
