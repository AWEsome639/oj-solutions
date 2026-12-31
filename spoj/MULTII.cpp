#include <cstdio>
#include <cstring>
static int par_rem[10005];
static int par_dig[10005];
static char outbuf[20005];
int main() {
    int N, m, caseNo = 0;
    while (scanf("%d %d", &N, &m) == 2) {
        int ok[10];
        for (int i = 0; i < 10; ++i) ok[i] = 1;
        for (int i = 0; i < m; ++i) { int d; if (scanf("%d", &d) != 1) { d = 0; } if (d >= 0 && d <= 9) ok[d] = 0; }
        ++caseNo;
        if (N == 0) { printf("Case %d: 0\n", caseNo); continue; }
        for (int i = 0; i < N; ++i) { par_rem[i] = -2; par_dig[i] = -1; }
        int q[10005], qh = 0, qt = 0;
        int found = -1;
        for (int d = 1; d <= 9; ++d) {
            if (!ok[d]) continue;
            int r = d % N;
            if (par_rem[r] == -2) { par_rem[r] = -1; par_dig[r] = d; q[qt++] = r; }
            if (r == 0) { found = 0; break; }
        }
        if (found < 0) {
            while (qh < qt) {
                int r = q[qh++];
                int done = 0;
                for (int d = 0; d <= 9; ++d) {
                    if (!ok[d]) continue;
                    int nr = (int)(((long long)r * 10 + d) % N);
                    if (par_rem[nr] == -2) {
                        par_rem[nr] = r; par_dig[nr] = d; q[qt++] = nr;
                        if (nr == 0) { found = 0; done = 1; break; }
                    }
                }
                if (done) break;
            }
        }
        if (found < 0 || par_rem[0] == -2) { printf("Case %d: -1\n", caseNo); continue; }
        int len = 0, cur = 0;
        while (cur != -1) { outbuf[len++] = (char)('0' + par_dig[cur]); cur = par_rem[cur]; }
        printf("Case %d: ", caseNo);
        for (int i = len - 1; i >= 0; --i) putchar(outbuf[i]);
        putchar('\n');
    }
    return 0;
}
