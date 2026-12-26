#include <bits/stdc++.h>
using namespace std;

static const int MAXST = 500005;
static int nxt[MAXST][26];
static int slen[MAXST], slink[MAXST];
static char s1[250005], s2[250005];

int main() {
    if (scanf("%s", s1) != 1) return 0;
    if (scanf("%s", s2) != 1) { printf("0\n"); return 0; }
    memset(nxt, -1, sizeof(nxt));
    int sz = 1, last = 0;
    slen[0] = 0;
    slink[0] = -1;
    for (int i = 0; s1[i]; i++) {
        int c = s1[i] - 'a';
        int cur = sz++;
        slen[cur] = slen[last] + 1;
        int p = last;
        while (p != -1 && nxt[p][c] == -1) {
            nxt[p][c] = cur;
            p = slink[p];
        }
        if (p == -1) {
            slink[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (slen[p] + 1 == slen[q]) {
                slink[cur] = q;
            } else {
                int clone = sz++;
                slen[clone] = slen[p] + 1;
                memcpy(nxt[clone], nxt[q], sizeof(nxt[q]));
                slink[clone] = slink[q];
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = slink[p];
                }
                slink[q] = slink[cur] = clone;
            }
        }
        last = cur;
    }
    int v = 0, l = 0, best = 0;
    for (int i = 0; s2[i]; i++) {
        int c = s2[i] - 'a';
        while (v != 0 && nxt[v][c] == -1) {
            v = slink[v];
            l = slen[v];
        }
        if (nxt[v][c] != -1) {
            v = nxt[v][c];
            l++;
        } else {
            v = 0;
            l = 0;
        }
        if (l > best) best = l;
    }
    printf("%d\n", best);
    return 0;
}
