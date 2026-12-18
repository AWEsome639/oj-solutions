#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXS = 200015;

int ch[MAXS][26];
int linkv[MAXS], maxlen[MAXS], occ[MAXS];
int bucket[MAXN + 2], orderv[MAXS], diffarr[MAXN + 2];
char strbuf[MAXN];

namespace FastIO {
const int BUFSZ = 1 << 20;
char ibuf[BUFSZ];
int ipos = 0, ilen = 0;
inline char getChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}
inline int readInt() {
    char c = getChar();
    while (c < '0' || c > '9') c = getChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    return x;
}
inline int readString(char *s) {
    char c = getChar();
    while (c < 'a' || c > 'z') c = getChar();
    int len = 0;
    while (c >= 'a' && c <= 'z') {
        s[len++] = c;
        c = getChar();
    }
    s[len] = '\0';
    return len;
}
} // namespace FastIO

int main() {
    int T = FastIO::readInt();
    string out;
    while (T--) {
        int n = FastIO::readString(strbuf);
        int k = FastIO::readInt();

        // Build suffix automaton
        int tot = 1, last = 1;
        maxlen[1] = 0;
        linkv[1] = -1;
        occ[1] = 0;
        memset(ch[1], 0, sizeof(ch[1]));

        for (int i = 0; i < n; i++) {
            int c = strbuf[i] - 'a';
            int cur = ++tot;
            maxlen[cur] = maxlen[last] + 1;
            occ[cur] = 1;
            memset(ch[cur], 0, sizeof(ch[cur]));
            int p = last;
            while (p != -1 && ch[p][c] == 0) {
                ch[p][c] = cur;
                p = linkv[p];
            }
            if (p == -1) {
                linkv[cur] = 1;
            } else {
                int q = ch[p][c];
                if (maxlen[p] + 1 == maxlen[q]) {
                    linkv[cur] = q;
                } else {
                    int clone = ++tot;
                    maxlen[clone] = maxlen[p] + 1;
                    linkv[clone] = linkv[q];
                    occ[clone] = 0;
                    memcpy(ch[clone], ch[q], sizeof(ch[q]));
                    while (p != -1 && ch[p][c] == q) {
                        ch[p][c] = clone;
                        p = linkv[p];
                    }
                    linkv[q] = clone;
                    linkv[cur] = clone;
                }
            }
            last = cur;
        }

        // Counting sort states by maxlen
        memset(bucket, 0, sizeof(int) * (n + 2));
        for (int i = 1; i <= tot; i++) bucket[maxlen[i]]++;
        for (int i = 1; i <= n; i++) bucket[i] += bucket[i - 1];
        for (int i = tot; i >= 1; i--) orderv[bucket[maxlen[i]]--] = i;

        // Propagate endpos sizes from longer to shorter
        for (int i = tot; i >= 2; i--) {
            int v = orderv[i];
            if (linkv[v] > 0) occ[linkv[v]] += occ[v];
        }

        // For each state with occ == k, all lengths in (maxlen[link], maxlen]
        // gain one valid distinct substring
        memset(diffarr, 0, sizeof(int) * (n + 2));
        for (int v = 2; v <= tot; v++) {
            if (occ[v] == k) {
                int lo = maxlen[linkv[v]] + 1;
                int hi = maxlen[v];
                diffarr[lo]++;
                diffarr[hi + 1]--;
            }
        }

        int running = 0, best = 0, ans = -1;
        for (int L = 1; L <= n; L++) {
            running += diffarr[L];
            if (running > 0 && running >= best) {
                best = running;
                ans = L;
            }
        }

        char tmp[16];
        int len = sprintf(tmp, "%d\n", ans);
        out.append(tmp, len);
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
