#include <bits/stdc++.h>
using namespace std;

/* Build the Aho-Corasick automaton over the binary alphabet, mark every node
   that is the end of a virus pattern or whose fail chain contains such an end.
   An infinite safe code exists iff, after completing the transition table, the
   graph of safe states reachable from the root contains a directed cycle. */

static const int MAXN = 30005;

int nxt[MAXN][2];       /* completed transition table */
int failNode[MAXN];
bool danger[MAXN];      /* true if this state must be avoided */
bool visited[MAXN];     /* DFS: fully explored */
bool onStack[MAXN];     /* DFS: currently on the recursion path */
int tot = 0;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    static char buf[30005];
    for (int i = 0; i < n; ++i) {
        if (scanf("%s", buf) != 1) break;
        int p = 0;
        for (int j = 0; buf[j] != '\0'; ++j) {
            int c = buf[j] - '0';
            if (nxt[p][c] == 0) {
                nxt[p][c] = ++tot;
            }
            p = nxt[p][c];
        }
        danger[p] = true;   /* a virus code ends at this node */
    }

    /* Build failure links level by level. */
    queue<int> q;
    for (int c = 0; c < 2; ++c) {
        int v = nxt[0][c];
        if (v != 0) {
            failNode[v] = 0;
            q.push(v);
        } else {
            nxt[0][c] = 0;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (danger[failNode[u]]) danger[u] = true;  /* inherit danger via fail chain */
        for (int c = 0; c < 2; ++c) {
            int v = nxt[u][c];
            if (v != 0) {
                failNode[v] = nxt[failNode[u]][c];
                q.push(v);
            } else {
                nxt[u][c] = nxt[failNode[u]][c];    /* missing edge: follow fail link */
            }
        }
    }

    /* Iterative DFS from the root, staying on safe states, looking for a cycle. */
    bool hasCycle = false;
    if (!danger[0]) {
        vector<int> nodeStack;
        vector<int> edgeIter;

        visited[0] = true;
        onStack[0] = true;
        nodeStack.push_back(0);
        edgeIter.push_back(0);

        while (!nodeStack.empty()) {
            int u = nodeStack.back();
            if (edgeIter.back() >= 2) {
                onStack[u] = false;
                nodeStack.pop_back();
                edgeIter.pop_back();
                continue;
            }
            int c = edgeIter.back()++;
            int v = nxt[u][c];
            if (danger[v]) continue;            /* a virus state may not be used */
            if (onStack[v]) { hasCycle = true; break; }
            if (visited[v]) continue;           /* explored before, known to be safe */
            visited[v] = true;
            onStack[v] = true;
            nodeStack.push_back(v);
            edgeIter.push_back(0);
        }
    }

    printf("%s\n", hasCycle ? "TAK" : "NIE");
    return 0;
}
