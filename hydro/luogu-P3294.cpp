#include <bits/stdc++.h>
using namespace std;

// Trie over reversed words: a suffix of s becomes a prefix in the reversed trie.
static int nxt[510005][26];
static int markNode[510005];   // trie node -> word id (0 if not a word end)
static int lastWord[510005];   // nearest word-end trie node on the path (0 = virtual root)
static int triePar[510005];

static char buf[510005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int nodes = 1;
    vector<int> wordNode(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%s", buf);
        int len = (int)strlen(buf);
        int cur = 0;
        for (int j = len - 1; j >= 0; j--) {
            int c = buf[j] - 'a';
            if (nxt[cur][c] == 0) nxt[cur][c] = nodes++;
            cur = nxt[cur][c];
        }
        markNode[cur] = i;
        wordNode[i] = cur;
    }

    // Compressed tree: node 0 is the virtual root, nodes 1..n are the words.
    // parent(word) = nearest proper suffix word (a word that is a suffix of it).
    vector<int> par(n + 1, 0);
    vector<vector<int> > ch(n + 1);

    vector<int> que;
    que.reserve(nodes);
    que.push_back(0);
    lastWord[0] = 0;
    triePar[0] = 0;
    for (size_t q = 0; q < que.size(); q++) {
        int v = que[q];
        for (int c = 0; c < 26; c++) {
            int u = nxt[v][c];
            if (u == 0) continue;
            triePar[u] = v;
            if (markNode[u] != 0) {
                int pid = markNode[lastWord[v]];
                par[markNode[u]] = pid;
                ch[pid].push_back(markNode[u]);
                lastWord[u] = u;
            } else {
                lastWord[u] = lastWord[v];
            }
            que.push_back(u);
        }
    }

    // 1) subtree sizes: plain preorder, then accumulate in reverse
    vector<int> sz(n + 1, 0);
    vector<int> pre;
    pre.reserve(n + 1);
    vector<int> stk;
    stk.reserve(n + 1);
    stk.push_back(0);
    while (!stk.empty()) {
        int v = stk.back();
        stk.pop_back();
        pre.push_back(v);
        for (size_t i = 0; i < ch[v].size(); i++) stk.push_back(ch[v][i]);
    }
    for (int i = (int)pre.size() - 1; i >= 0; i--) {
        int v = pre[i];
        sz[v] = 1;
        for (size_t j = 0; j < ch[v].size(); j++) sz[v] += sz[ch[v][j]];
    }

    // 2) smaller subtree first (exchange argument)
    for (int v = 0; v <= n; v++) {
        if (ch[v].size() > 1) {
            sort(ch[v].begin(), ch[v].end(), [&](int a, int b) { return sz[a] < sz[b]; });
        }
    }

    // 3) DFS preorder numbering, each node pays dfn[v] - dfn[parent]
    vector<int> dfn(n + 1, 0);
    long long ans = 0;
    vector<int> st2;
    st2.push_back(0);
    int cnt = 0;
    dfn[0] = 0;
    while (!st2.empty()) {
        int v = st2.back();
        st2.pop_back();
        if (v != 0) dfn[v] = ++cnt;
        ans += (long long)dfn[v] - dfn[par[v]];
        for (int i = (int)ch[v].size() - 1; i >= 0; i--) st2.push_back(ch[v][i]);
    }

    printf("%lld\n", ans);
    return 0;
}
