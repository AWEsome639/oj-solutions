#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
static char S[512];
static char R[512];
static char ch[256];
static char qn[256];
static int f[512][512];
int main() {
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%s", S);
        int L = (int)strlen(S);
        int n; scanf("%d", &n);
        for (int qi = 0; qi < n; qi++) {
            scanf("%s", R);
            int M = 0;
            for (int k = 0; R[k]; k++) {
                char cc = R[k];
                char qq = 0;
                if (R[k + 1] == '?' || R[k + 1] == '*' || R[k + 1] == '+') { qq = R[k + 1]; k++; }
                ch[M] = cc; qn[M] = qq; M++;
            }
            for (int i = L; i >= 0; i--) {
                f[i][M] = i;
                for (int j = M - 1; j >= 0; j--) {
                    int best = -1;
                    char c = ch[j], q = qn[j];
                    if (q == 0) {
                        if (i < L && S[i] == c) best = f[i + 1][j + 1];
                    } else if (q == '?') {
                        best = f[i][j + 1];
                        if (i < L && S[i] == c && f[i + 1][j + 1] > best) best = f[i + 1][j + 1];
                    } else if (q == '*') {
                        best = f[i][j + 1];
                        if (i < L && S[i] == c && f[i + 1][j] > best) best = f[i + 1][j];
                    } else {
                        if (i < L && S[i] == c) {
                            best = f[i + 1][j + 1];
                            if (f[i + 1][j] > best) best = f[i + 1][j];
                        }
                    }
                    f[i][j] = best;
                }
            }
            int st = -1;
            for (int i = 0; i <= L; i++) if (f[i][0] >= 0) { st = i; break; }
            if (st < 0) printf("-1\n");
            else { for (int k = st; k < f[st][0]; k++) putchar(S[k]); putchar('\n'); }
        }
    }
    return 0;
}
