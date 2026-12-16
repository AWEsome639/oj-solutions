#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;

static int nxt[MAXN][26];
static int failLink[MAXN];
static int endCount[MAXN];
static unsigned char reached[MAXN];
static int que[MAXN];

class FastInput {
    static const int BUFSIZE = 1 << 20;
    char buffer[BUFSIZE];
    int length;
    int position;

public:
    FastInput() : length(0), position(0) {}

    inline char getChar() {
        if (position >= length) {
            length = (int)fread(buffer, 1, BUFSIZE, stdin);
            position = 0;
            if (length <= 0) return 0;
        }
        return buffer[position++];
    }

    int nextInt() {
        char c = getChar();
        while (c < '0' || c > '9') c = getChar();
        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = getChar();
        }
        return value;
    }

    void nextString(char *s, int &len) {
        char c = getChar();
        while (c < 'a' || c > 'z') c = getChar();
        len = 0;
        while (c >= 'a' && c <= 'z') {
            s[len++] = c;
            c = getChar();
        }
        s[len] = '\0';
    }
};

int main() {
    FastInput input;

    int n = input.nextInt();

    memset(nxt, -1, sizeof(nxt));

    int nodeCount = 0;
    static char str[MAXN];

    for (int i = 0; i < n; ++i) {
        int len;
        input.nextString(str, len);

        int p = 0;
        for (int j = 0; j < len; ++j) {
            int c = str[j] - 'a';
            if (nxt[p][c] == -1) {
                nxt[p][c] = ++nodeCount;
            }
            p = nxt[p][c];
        }
        ++endCount[p];
    }

    int textLength;
    input.nextString(str, textLength);

    // Build failure links and complete the automaton transitions.
    int head = 0;
    int tail = 0;

    for (int c = 0; c < 26; ++c) {
        int u = nxt[0][c];
        if (u == -1) {
            nxt[0][c] = 0;
        } else {
            failLink[u] = 0;
            que[tail++] = u;
        }
    }

    while (head < tail) {
        int v = que[head++];
        int f = failLink[v];

        for (int c = 0; c < 26; ++c) {
            int u = nxt[v][c];
            if (u == -1) {
                nxt[v][c] = nxt[f][c];
            } else {
                failLink[u] = nxt[f][c];
                que[tail++] = u;
            }
        }
    }

    // Scan the text and mark all automaton states reached.
    int state = 0;
    for (int i = 0; i < textLength; ++i) {
        state = nxt[state][str[i] - 'a'];
        reached[state] = 1;
    }

    // Propagate marks along failure links in reverse BFS order.
    for (int i = nodeCount - 1; i >= 0; --i) {
        int v = que[i];
        if (reached[v]) {
            reached[failLink[v]] = 1;
        }
    }

    long long answer = 0;
    for (int v = 1; v <= nodeCount; ++v) {
        if (reached[v] && endCount[v] > 0) {
            answer += endCount[v];
        }
    }

    printf("%lld\n", answer);
    return 0;
}
