#include <bits/stdc++.h>
using namespace std;

static char inbuf[1 << 20];
static size_t inpos = 0, inlen = 0;

static inline char gc() {
    if (inpos >= inlen) {
        inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (!inlen) return 0;
    }
    return inbuf[inpos++];
}

static int readInt() {
    char c;
    do { c = gc(); } while (c && c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static void readRow(char *s, int len) {
    char c;
    do { c = gc(); } while (c && c <= ' ');
    for (int i = 0; i < len; i++) { s[i] = c; if (i + 1 < len) c = gc(); }
    s[len] = 0;
}

static char paper[1005][1005];
static unsigned char cov[1005][1005];
static pair<int, int> offs[1000005];

int main() {
    int q = readInt();
    while (q--) {
        int n = readInt(), m = readInt(), a = readInt(), b = readInt();
        for (int i = 0; i < n; i++) readRow(paper[i], m);
        int baseR = -1, baseC = -1, cnt = 0;
        char row[1005];
        for (int i = 0; i < a; i++) {
            readRow(row, b);
            for (int j = 0; j < b; j++) {
                if (row[j] == 'x') {
                    if (baseR < 0) { baseR = i; baseC = j; }
                    offs[cnt].first = i - baseR;
                    offs[cnt].second = j - baseC;
                    cnt++;
                }
            }
        }
        for (int i = 0; i < n; i++) memset(cov[i], 0, m);
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            for (int j = 0; j < m; j++) {
                if (paper[i][j] != 'x' || cov[i][j]) continue;
                for (int t = 0; t < cnt; t++) {
                    int rr = i + offs[t].first;
                    int cc = j + offs[t].second;
                    if (rr < 0 || rr >= n || cc < 0 || cc >= m ||
                        paper[rr][cc] != 'x' || cov[rr][cc]) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) break;
                for (int t = 0; t < cnt; t++) {
                    cov[i + offs[t].first][j + offs[t].second] = 1;
                }
            }
        }
        fputs(ok ? "TAK\n" : "NIE\n", stdout);
    }
    return 0;
}
