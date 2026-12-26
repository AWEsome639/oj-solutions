#include <bits/stdc++.h>
using namespace std;

static const int MAXST = 180005;
static int nxt[MAXST][26];
static int slen[MAXST], slink[MAXST];
static long long cnt[MAXST];
static char s_[90005];
static int ord_[MAXST], bucket_[90005];

int main() {
    if (scanf("%s", s_) != 1) return 0;
    int n = (int)strlen(s_);
    int sz = 1, last = 0;
    slen[0] = 0;
    slink[0] = -1;
    memset(nxt[0], -1, sizeof(nxt[0]));
    for (int i = 0; i < n; i++) {
        int c = s_[i] - 'a';
        int cur = sz++;
        memset(nxt[cur], -1, sizeof(nxt[cur]));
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
    // counting sort by slen ascending
    for (int i = 0; i <= n; i++) bucket_[i] = 0;
    for (int v = 0; v < sz; v++) bucket_[slen[v]]++;
    for (int i = 1; i <= n; i++) bucket_[i] += bucket_[i - 1];
    for (int v = sz - 1; v >= 0; v--) ord_[--bucket_[slen[v]]] = v;
    // compute number of nonempty paths from each state
    cnt[0] = 0;
    for (int idx = sz - 1; idx >= 0; idx--) {
        int v = ord_[idx];
        long long total = 0;
        for (int c = 0; c < 26; c++) {
            int u = nxt[v][c];
            if (u != -1) total += 1 + cnt[u];
        }
        cnt[v] = total;
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    string out;
    out.reserve(1 << 20);
    for (int qi = 0; qi < Q; qi++) {
        long long k;
        if (scanf("%lld", &k) != 1) break;
        int v = 0;
        while (true) {
            bool done = false;
            for (int c = 0; c < 26; c++) {
                int u = nxt[v][c];
                if (u == -1) continue;
                long long block = 1 + cnt[u];
                if (k > block) {
                    k -= block;
                } else {
                    out.push_back((char)('a' + c));
                    if (k == 1) { done = true; }
                    else { k -= 1; v = u; }
                    break;
                }
            }
            if (done) break;
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
