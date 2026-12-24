#include <bits/stdc++.h>
using namespace std;
static const int MAXNODE = 1000005;
static const int LOG = 15;
static int up[LOG][MAXNODE];
static int dep[MAXNODE];
static int firstChild[MAXNODE];
static int nextSibling[MAXNODE];
static int lexRank[MAXNODE];
static unsigned char nodeChar[MAXNODE];
static inline int climbNode(int u, int steps) {
    for (int k = 0; k < LOG; ++k)
        if ((steps >> k) & 1) u = up[k][u];
    return u;
}
int main() {
    int N, T;
    if (scanf("%d %d", &N, &T) != 2) return 0;
    for (int k = 0; k < LOG; ++k) up[k][0] = 0;
    dep[0] = 0;
    firstChild[0] = -1;
    nodeChar[0] = 0;
    int nodes = 1;
    vector<int> cur(N, 0);
    vector<int> Cs(T), Ps(T);
    vector<unsigned char> sAll((size_t)T * N);
    vector<int> states((size_t)T * N);
    for (int season = 0; season < T; ++season) {
        int C, P;
        static char S[205];
        scanf("%d %s %d", &C, S, &P);
        Cs[season] = C; Ps[season] = P;
        size_t base = (size_t)season * N;
        for (int i = 0; i < N; ++i) {
            sAll[base + i] = (unsigned char)(S[i] - 'a');
            int u = cur[i];
            int st = C < dep[u] ? C : dep[u];
            u = climbNode(u, st);
            int ch = S[i] - 'a';
            int v = firstChild[u];
            while (v != -1 && (int)nodeChar[v] != ch) v = nextSibling[v];
            if (v == -1) {
                v = nodes++;
                nodeChar[v] = (unsigned char)ch;
                dep[v] = dep[u] + 1;
                up[0][v] = u;
                for (int k = 1; k < LOG; ++k) up[k][v] = up[k - 1][up[k - 1][v]];
                nextSibling[v] = firstChild[u];
                firstChild[u] = v;
                firstChild[v] = -1;
            }
            cur[i] = v;
            states[base + i] = v;
        }
    }
    // preorder DFS of trie: node string precedes extensions, children by char ascending
    vector<int> stackNodes;
    stackNodes.reserve(nodes);
    stackNodes.push_back(0);
    int timer = 0;
    int buf[26];
    while (!stackNodes.empty()) {
        int v = stackNodes.back();
        stackNodes.pop_back();
        lexRank[v] = timer++;
        int cnt = 0;
        for (int u = firstChild[v]; u != -1; u = nextSibling[u]) buf[cnt++] = u;
        for (int i = 1; i < cnt; ++i) {
            int x = buf[i], j = i - 1;
            while (j >= 0 && nodeChar[buf[j]] > nodeChar[x]) { buf[j + 1] = buf[j]; --j; }
            buf[j + 1] = x;
        }
        for (int i = cnt - 1; i >= 0; --i) stackNodes.push_back(buf[i]);
    }
    string out;
    out.reserve((size_t)T * 4);
    vector<pair<int, int>> arr(N);
    for (int season = 0; season < T; ++season) {
        size_t base = (size_t)season * N;
        for (int i = 0; i < N; ++i) arr[i] = {lexRank[states[base + i]], i};
        sort(arr.begin(), arr.end());
        out += to_string(arr[Ps[season] - 1].second + 1);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
