// LOJ 529 - "LibreOJ beta Round #5" Natural Language
// -----------------------------------------------------------------------------
// Task: for every string over {N,V}, print (a,b):
//   a=1 iff it is an English structure, b=1 iff it is a Chinese structure.
// Grammars (N is the nonterminal, N/V are terminals):
//   Chinese : N -> N | NV | NVN
//   English : N -> N | NV | NVN | VN
//
// Characterization (proof):
//   In both grammars the leaf "N" may be replaced by "NV" or "NVN"; that appends
//   exactly one token, either "V" or "VN", to the right end of the current word.
//   Repeating this from the initial "N" yields N(V|VN)*: every string that starts
//   with N and contains no adjacent "NN" (a token is V or VN, so each N except the
//   first has exactly one V in front of it, and extra V's are plain V tokens).
//   English additionally has N -> VN, which only prepends "V" to any derivable
//   word, so L_English = V* N (V|VN)* = { w : w has at least one N, no "NN" }.
//   L_Chinese = N(V|VN)* = { w : w starts with N, no "NN" }.
//   Both directions are immediate by induction on the length; no other condition
//   is needed. Hence a single left-to-right pass per string decides both.
//
// Historical failure (submission 2643291, 78/100): the code cached stdin in a
// fixed 8 MiB static buffer and called fread() once. Testcase lang20.in is
// 9,721,551 bytes, so everything past byte 8,388,608 was silently dropped; the
// last line was then parsed as a prefix and the judge reported
//   "10th line differ - expected: '1 0', found: '0 0'".
// Fix: read the whole stream until EOF, growing the buffer, never clamping.
//
// Complexity: O(L) time for L = total input bytes, O(L) memory for the buffer.
//
// Subtask coverage (M = max string length):
//   #1 M<=35 (17)  #2 M<=200 (24)  #3 M<=2000 (24)  #4 M<=1e5, <=100 N's (13)
//   #5 M<=1e6 (22) -- the only one the old code missed, purely because of IO.
//
// Pure ASCII source. Standard I/O only, no files.
// -----------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>

static char *g_buf = 0;
static size_t g_cap = 0;
static size_t g_len = 0;

// Read stdin completely. The buffer doubles as needed; no fixed limit.
static void slurp() {
    g_cap = 1u << 20;
    g_buf = (char *)malloc(g_cap);
    if (!g_buf) exit(1);
    for (;;) {
        if (g_len == g_cap) {
            size_t ncap = g_cap << 1;
            if (ncap < g_cap) exit(1);          // size_t overflow guard
            char *nb = (char *)realloc(g_buf, ncap);
            if (!nb) exit(1);
            g_buf = nb;
            g_cap = ncap;
        }
        size_t got = fread(g_buf + g_len, 1, g_cap - g_len, stdin);
        g_len += got;
        if (got == 0) break;                    // EOF (or error): stop
    }
}

int main() {
    slurp();

    size_t p = 0;
    int T = 0;
    while (p < g_len && (g_buf[p] < '0' || g_buf[p] > '9')) ++p;
    while (p < g_len && g_buf[p] >= '0' && g_buf[p] <= '9') T = T * 10 + (g_buf[p++] - '0');

    for (int t = 0; t < T; ++t) {
        // Skip whitespace (and anything else) up to the next N/V.
        while (p < g_len && g_buf[p] != 'N' && g_buf[p] != 'V') ++p;
        size_t st = p;
        while (p < g_len && (g_buf[p] == 'N' || g_buf[p] == 'V')) ++p;
        size_t len = p - st;

        int hasN = 0;
        int noNN = 1;
        int firstN = 0;
        for (size_t i = 0; i < len; ++i) {
            if (g_buf[st + i] == 'N') {
                hasN = 1;
                if (i == 0) firstN = 1;
                if (i + 1 < len && g_buf[st + i + 1] == 'N') { noNN = 0; }
            }
        }
        int a = (hasN && noNN) ? 1 : 0;
        int b = (firstN && noNN) ? 1 : 0;
        printf("%d %d\n", a, b);   // T <= 10, no output buffer needed
    }
    return 0;
}
