// LOJ 531 LibreOJ  Round #5
//  a a  i  f[i]=a/ a -> i
//  12n  W/L/D
//    0 = L L = W W  = L = D
//  i  f[i] f[u]
//  f  O(n) n,q<=1e6
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
using namespace std;

typedef long long ll;
static char *ibuf;
static size_t ipos, ilen;
static inline int rdInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return x;
}

int main() {
    const size_t BUFSZ = 1u << 25;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;
    int n = rdInt(), q = rdInt();
    vector<int> f(n + 1), g(n + 1), cnt(n + 1), que(n + 1);
    vector<signed char> val(n + 1);
    for (int i = 1; i <= n; i++) f[i] = rdInt();
    memset(&val[0], 0, n + 1);
    char *out = (char *)malloc((size_t)q * 3);
    size_t on = 0;
    for (int qi = 0; qi < q; qi++) {
        int u = rdInt(), v = rdInt();
        memcpy(&g[0], &f[0], sizeof(int) * (n + 1));
        g[u] = v;
        memset(&cnt[0], 0, sizeof(int) * (n + 1));
        for (int i = 1; i <= n; i++) cnt[g[i]]++;
        memset(&val[0], 0, n + 1);
        int head = 0, tail = 0;
        for (int i = 1; i <= n; i++) if (cnt[i] == 0) { val[i] = -1; que[tail++] = i; }
        while (head < tail) {
            int x = que[head++];
            int p = g[x];
            if (val[p] != 0) continue;
            if (val[x] == -1) { val[p] = 1; que[tail++] = p; }
            else { if (--cnt[p] == 0) { val[p] = -1; que[tail++] = p; } }
        }
        int r;
        if (val[1] == 1) r = 1; else if (val[1] == -1) r = 0; else r = 2;
        out[on++] = char('0' + r); out[on++] = '\n';
    }
    fwrite(out, 1, on, stdout);
    return 0;
}
