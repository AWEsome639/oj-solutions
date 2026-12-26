#include <bits/stdc++.h>
using namespace std;

static int par[26];
int findr(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char w[1100];
    while (T--) {
        int N;
        scanf("%d", &N);
        int indeg[26] = {0}, outdeg[26] = {0}, present[26] = {0};
        for (int i = 0; i < 26; i++) par[i] = i;
        for (int i = 0; i < N; i++) {
            scanf("%s", w);
            int a = w[0] - 'a';
            int b = w[strlen(w) - 1] - 'a';
            outdeg[a]++; indeg[b]++;
            present[a] = present[b] = 1;
            int ra = findr(a), rb = findr(b);
            if (ra != rb) par[ra] = rb;
        }
        int root = -1;
        bool conn = true;
        for (int i = 0; i < 26; i++) {
            if (!present[i]) continue;
            int r = findr(i);
            if (root == -1) root = r;
            else if (root != r) conn = false;
        }
        int plus = 0, minus = 0;
        bool degok = true;
        for (int i = 0; i < 26; i++) {
            if (!present[i]) continue;
            int d = outdeg[i] - indeg[i];
            if (d == 1) plus++;
            else if (d == -1) minus++;
            else if (d != 0) degok = false;
        }
        bool ok = conn && degok && ((plus == 0 && minus == 0) || (plus == 1 && minus == 1));
        printf("%s\n", ok ? "Ordering is possible." : "The door cannot be opened.");
    }
    return 0;
}
