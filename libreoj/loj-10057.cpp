// LOJ #10057 Keywords Search (ybt 2.4 example 1, original HDU 2222)
// Count how many DISTINCT patterns appear in the text.
// Algorithm: Aho-Corasick automaton.
//   trie over patterns; BFS builds fail links (last[] is an optimisation,
//   we just walk fail chain and use a per-text-case "vis" stamp so each
//   pattern node is counted at most once).
// Complexity O(sum|pat| * 26 + |text| * (amortised fail walks)) per case.
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXN = 500005;   // n <= 1e4, |pat| <= 50  =>  <= 5e5 nodes
static const int ALPHA = 26;

static int ch[MAXN][ALPHA];
static int fail[MAXN];
static int cntEnd[MAXN];   // number of patterns ending exactly here
static int vis[MAXN];      // per-text-case stamp
static int stamp = 0;

static int q[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        int nodeCnt = 1;
        memset(ch[0], 0, sizeof(ch[0]));
        cntEnd[0] = 0;

        char buf[64];
        for (int i = 0; i < n; ++i) {
            scanf("%s", buf);
            int u = 0;
            for (int j = 0; buf[j]; ++j) {
                int c = buf[j] - 'a';
                if (!ch[u][c]) {
                    memset(ch[nodeCnt], 0, sizeof(ch[nodeCnt]));
                    cntEnd[nodeCnt] = 0;
                    ch[u][c] = nodeCnt++;
                }
                u = ch[u][c];
            }
            cntEnd[u]++;   // duplicate patterns still stored; vis handles dedup
        }

        // BFS over the trie to build fail links.
        int head = 0, tail = 0;
        for (int c = 0; c < ALPHA; ++c) {
            int v = ch[0][c];
            if (v) { fail[v] = 0; q[tail++] = v; }
        }
        while (head < tail) {
            int u = q[head++];
            for (int c = 0; c < ALPHA; ++c) {
                int v = ch[u][c];
                if (v) {
                    fail[v] = ch[fail[u]][c];
                    q[tail++] = v;
                } else {
                    ch[u][c] = ch[fail[u]][c];   // build transition table
                }
            }
        }

        // Scan the text.
        ++stamp;
        if (stamp == 0) { memset(vis, 0, sizeof(vis)); stamp = 1; }

        long long answer = 0;
        // text can be up to 1e6 chars; read it with a growable buffer
        size_t cap = 1 << 20, len = 0;
        char *text = (char *)malloc(cap);
        int c;
        // skip whitespace
        do { c = getchar(); } while (c != EOF && (c == ' ' || c == '\n' || c == '\r' || c == '\t'));
        while (c != EOF && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            if (len + 2 > cap) { cap <<= 1; text = (char *)realloc(text, cap); }
            text[len++] = (char)c;
            c = getchar();
        }
        text[len] = 0;

        int u = 0;
        for (size_t i = 0; i < len; ++i) {
            u = ch[u][text[i] - 'a'];
            for (int p = u; p && vis[p] != stamp; p = fail[p]) {
                vis[p] = stamp;
                answer += cntEnd[p];
            }
        }
        free(text);

        printf("%lld\n", answer);
    }
    return 0;
}
