#include <bits/stdc++.h>
using namespace std;

// Suffix automaton: for each state, occ = size of endpos set.
// Answer = max over states with occ > 1 of occ * maxlen.
const int MAXN = 2000005;

static int nxt[MAXN][26];
static int linkv[MAXN];
static int maxlen[MAXN];
static int occ[MAXN];
static int bucket[MAXN];
static int order_[MAXN];

static int sz, last;

void sam_init(void) {
    sz = 1;
    last = 0;
    linkv[0] = -1;
    maxlen[0] = 0;
    occ[0] = 0;
    memset(nxt[0], 0, sizeof(nxt[0]));
}

void sam_extend(int c) {
    int cur = sz++;
    maxlen[cur] = maxlen[last] + 1;
    occ[cur] = 1;
    memset(nxt[cur], 0, sizeof(nxt[cur]));
    int p = last;
    while (p != -1 && nxt[p][c] == 0) {
        nxt[p][c] = cur;
        p = linkv[p];
    }
    if (p == -1) {
        linkv[cur] = 0;
    } else {
        int q = nxt[p][c];
        if (maxlen[p] + 1 == maxlen[q]) {
            linkv[cur] = q;
        } else {
            int clone = sz++;
            maxlen[clone] = maxlen[p] + 1;
            memcpy(nxt[clone], nxt[q], sizeof(nxt[q]));
            linkv[clone] = linkv[q];
            occ[clone] = 0;
            while (p != -1 && nxt[p][c] == q) {
                nxt[p][c] = clone;
                p = linkv[p];
            }
            linkv[q] = clone;
            linkv[cur] = clone;
        }
    }
    last = cur;
}

int main(void) {
    static char s[1000005];
    if (scanf("%s", s) != 1) return 0;
    int n = (int)strlen(s);
    sam_init();
    for (int i = 0; i < n; i++) sam_extend(s[i] - 'a');
    // counting sort all states by maxlen (ascending)
    for (int i = 0; i <= n; i++) bucket[i] = 0;
    for (int i = 0; i < sz; i++) bucket[maxlen[i]]++;
    for (int i = 1; i <= n; i++) bucket[i] += bucket[i - 1];
    for (int i = sz - 1; i >= 0; i--) order_[--bucket[maxlen[i]]] = i;
    // push occurrences from longer states to their suffix links
    long long ans = 0;
    for (int i = sz - 1; i >= 0; i--) {
        int v = order_[i];
        if (occ[v] > 1) {
            long long cand = (long long)occ[v] * maxlen[v];
            if (cand > ans) ans = cand;
        }
        if (linkv[v] != -1) occ[linkv[v]] += occ[v];
    }
    printf("%lld\n", ans);
    return 0;
}
