#include <bits/stdc++.h>
using namespace std;

static const int MAXNODE = 200005;

static int chArr[MAXNODE][26];   // trie edges, later completed into the automaton table
static int failArr[MAXNODE];     // failure link of each node
static int cntArr[MAXNODE];      // number of visits of each node while scanning the text
static int bfsOrder[MAXNODE];    // nodes in BFS order, depth is nondecreasing
static int endNode[MAXNODE];     // node reached after inserting pattern i
static char readBuf[1 << 23];    // whole input is read at once
static char outBuf[1 << 23];

int main() {
    size_t total = fread(readBuf, 1, sizeof(readBuf) - 1, stdin);
    readBuf[total] = '\0';
    char *p = readBuf;

    while (*p != '\0' && (*p < '0' || *p > '9')) ++p;
    int n = 0;
    while (*p >= '0' && *p <= '9') {
        n = n * 10 + (*p - '0');
        ++p;
    }

    int tot = 1;                 // node 1 is the root
    for (int i = 1; i <= n; ++i) {
        while (*p != '\0' && (*p < 'a' || *p > 'z')) ++p;
        int u = 1;
        while (*p >= 'a' && *p <= 'z') {
            int c = (*p) - 'a';
            if (chArr[u][c] == 0) {
                ++tot;
                chArr[u][c] = tot;
            }
            u = chArr[u][c];
            ++p;
        }
        endNode[i] = u;
    }

    // BFS: build failure links and complete the transition table
    int head = 0, tail = 0;
    for (int c = 0; c < 26; ++c) {
        int v = chArr[1][c];
        if (v != 0) {
            failArr[v] = 1;
            bfsOrder[tail++] = v;
        } else {
            chArr[1][c] = 1;
        }
    }
    while (head < tail) {
        int u = bfsOrder[head++];
        for (int c = 0; c < 26; ++c) {
            int v = chArr[u][c];
            if (v != 0) {
                failArr[v] = chArr[failArr[u]][c];
                bfsOrder[tail++] = v;
            } else {
                chArr[u][c] = chArr[failArr[u]][c];
            }
        }
    }

    // scan the text string
    while (*p != '\0' && (*p < 'a' || *p > 'z')) ++p;
    int u = 1;
    while (*p >= 'a' && *p <= 'z') {
        u = chArr[u][(*p) - 'a'];
        ++cntArr[u];
        ++p;
    }

    // push visits from deeper nodes to their failure links
    for (int i = tail - 1; i >= 0; --i) {
        int v = bfsOrder[i];
        cntArr[failArr[v]] += cntArr[v];
    }

    // answer every pattern by the node its insertion ended at
    int outLen = 0;
    for (int i = 1; i <= n; ++i) {
        int x = cntArr[endNode[i]];
        char tmp[16];
        int t = 0;
        if (x == 0) {
            tmp[t++] = '0';
        }
        while (x > 0) {
            tmp[t++] = (char)('0' + x % 10);
            x /= 10;
        }
        while (t > 0) outBuf[outLen++] = tmp[--t];
        outBuf[outLen++] = '\n';
    }
    fwrite(outBuf, 1, (size_t)outLen, stdout);
    return 0;
}
