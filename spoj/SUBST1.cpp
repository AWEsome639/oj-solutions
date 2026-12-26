#include <bits/stdc++.h>
using namespace std;

static const int MAXST = 100005;
static int nxt[MAXST][128];
static int slen[MAXST], slink[MAXST];
static char str_[50005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        scanf("%s", str_);
        int sz = 1, last = 0;
        slen[0] = 0;
        slink[0] = -1;
        memset(nxt[0], -1, sizeof(nxt[0]));
        for (int i = 0; str_[i]; i++) {
            int c = (int)(unsigned char)str_[i];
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
        long long ans = 0;
        for (int v = 1; v < sz; v++) ans += (long long)(slen[v] - slen[slink[v]]);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
