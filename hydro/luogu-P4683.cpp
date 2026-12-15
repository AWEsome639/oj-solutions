#include <bits/stdc++.h>
using namespace std;

// Type Printer: build a trie of all words. Every trie edge is walked
// twice (down + up) except the edges on the path to the word printed
// last, which are walked down only. Prints cost one each.
// So answer = 2 * edges - maxWordLength + n.
// Visit all branches except the deepest one with backtracking, then
// finish along the deepest branch and leave the letters there.

static const int MAXN = 500005;

static int head[MAXN];   // first child node of a node
static int nxt[MAXN];    // next sibling node
static char ech[MAXN];   // letter on the edge coming from the parent
static bool isword[MAXN];
static int hgt[MAXN];    // longest word length below this node, as a distance
static vector<char> ops;

static int nodeCnt;

static int newNode(int p, char c) {
    ++nodeCnt;
    ech[nodeCnt] = c;
    nxt[nodeCnt] = head[p];
    head[p] = nodeCnt;
    return nodeCnt;
}

static void insertWord(const string &w) {
    int u = 0;
    for (size_t i = 0; i < w.size(); i++) {
        char c = w[i];
        int v = head[u];
        while (v && ech[v] != c) v = nxt[v];
        if (!v) v = newNode(u, c);
        u = v;
    }
    isword[u] = true;
}

// Height of a subtree measured in edges to the longest terminal below.
static void calcHeight(int u) {
    int best = 0;
    for (int v = head[u]; v; v = nxt[v]) {
        calcHeight(v);
        if (hgt[v] + 1 > best) best = hgt[v] + 1;
    }
    hgt[u] = best;
}

// onPath: this node stands on the chain that ends at the last word.
static void walk(int u, bool onPath) {
    if (isword[u]) ops.push_back('P');

    int last = 0;
    if (onPath) {
        int best = -1;
        for (int v = head[u]; v; v = nxt[v]) {
            if (hgt[v] > best) {
                best = hgt[v];
                last = v;
            }
        }
    }

    for (int v = head[u]; v; v = nxt[v]) {
        if (v == last) continue;
        ops.push_back(ech[v]);
        walk(v, false);
        ops.push_back('-');
    }
    if (last) {
        ops.push_back(ech[last]);
        walk(last, true);
    }
}

int main(void) {
    char buf[64];
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%63s", buf) != 1) break;
        insertWord(string(buf));
    }

    calcHeight(0);
    walk(0, true);

    size_t m = ops.size();
    vector<char> out;
    out.reserve(m * 2 + 24);

    char dig[24];
    int dl = 0;
    size_t x = m;
    if (x == 0) dig[dl++] = '0';
    while (x > 0) {
        dig[dl++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (dl > 0) out.push_back(dig[--dl]);
    out.push_back('\n');

    for (size_t i = 0; i < m; i++) {
        out.push_back(ops[i]);
        out.push_back('\n');
    }
    fwrite(&out[0], 1, out.size(), stdout);
    return 0;
}
