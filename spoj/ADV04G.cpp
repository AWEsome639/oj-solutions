#include <bits/stdc++.h>
using namespace std;

struct Tok { char ch, op; };

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char S[405];
    static unsigned char reach[405], nxt[405];
    while (T--) {
        scanf("%s", S);
        int n;
        scanf("%d", &n);
        int L = (int)strlen(S);
        while (n--) {
            char r[405];
            scanf("%s", r);
            Tok pat[205];
            int m = 0;
            for (int j = 0; r[j]; ) {
                Tok t; t.ch = r[j]; t.op = ' ';
                if (r[j + 1] == '?' || r[j + 1] == '*' || r[j + 1] == '+') {
                    t.op = r[j + 1]; j += 2;
                } else j++;
                pat[m++] = t;
            }
            int bestLen = -1, bestStart = -1;
            for (int i = 0; i < L; ++i) {
                int slen = L - i;
                memset(reach, 0, slen + 1);
                reach[0] = 1;
                for (int j = 0; j < m; ++j) {
                    memset(nxt, 0, slen + 1);
                    char ch = pat[j].ch, op = pat[j].op;
                    if (op == ' ') {
                        for (int k = 0; k < slen; ++k)
                            if (reach[k] && S[i + k] == ch) nxt[k + 1] = 1;
                    } else if (op == '?') {
                        for (int k = 0; k <= slen; ++k)
                            if (reach[k]) {
                                nxt[k] = 1;
                                if (k < slen && S[i + k] == ch) nxt[k + 1] = 1;
                            }
                    } else if (op == '*') {
                        for (int k = 0; k <= slen; ++k) if (reach[k]) nxt[k] = 1;
                        for (int k = 0; k < slen; ++k)
                            if (nxt[k] && S[i + k] == ch) nxt[k + 1] = 1;
                    } else { // '+'
                        for (int k = 0; k < slen; ++k)
                            if (reach[k] && S[i + k] == ch) nxt[k + 1] = 1;
                        for (int k = 0; k < slen; ++k)
                            if (nxt[k] && S[i + k] == ch) nxt[k + 1] = 1;
                    }
                    memcpy(reach, nxt, slen + 1);
                }
                int localBest = -1;
                for (int k = slen; k >= 0; --k) if (reach[k]) { localBest = k; break; }
                if (localBest >= 0) { bestLen = localBest; bestStart = i; break; }
            }
            if (bestLen < 0) printf("-1\n");
            else if (bestLen == 0) printf("\n");
            else {
                for (int k = 0; k < bestLen; ++k) putchar(S[bestStart + k]);
                putchar('\n');
            }
        }
    }
    return 0;
}
