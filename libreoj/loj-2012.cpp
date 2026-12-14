#include <bits/stdc++.h>
using namespace std;

/* Trie over the reversed words.
   Minimal penalty = sum over words of (index - index of closest word-end
   ancestor), where words are numbered by a DFS of the trie and each node
   visits its children in increasing order of the number of word-ends in
   their subtree. */

struct Node {
    vector<pair<char, int> > ch;
    bool isWord;
    int sub;
    Node() : isWord(false), sub(0) {}
};

static vector<Node> tr;
static char buf[200005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    tr.reserve(600000);
    tr.push_back(Node());
    for (int i = 0; i < n; ++i) {
        if (scanf("%s", buf) != 1) return 0;
        int len = (int)strlen(buf);
        int cur = 0;
        for (int j = len - 1; j >= 0; --j) {
            char c = buf[j];
            int nx = -1;
            for (size_t t = 0; t < tr[cur].ch.size(); ++t)
                if (tr[cur].ch[t].first == c) { nx = tr[cur].ch[t].second; break; }
            if (nx == -1) {
                nx = (int)tr.size();
                tr.push_back(Node());
                tr[cur].ch.push_back(make_pair(c, nx));
            }
            cur = nx;
        }
        tr[cur].isWord = true;
    }

    int N = (int)tr.size();
    vector<int> par(N, -1);
    vector<int> bfs;
    bfs.reserve(N);
    bfs.push_back(0);
    for (size_t i = 0; i < bfs.size(); ++i) {
        int u = bfs[i];
        for (size_t t = 0; t < tr[u].ch.size(); ++t) {
            int v = tr[u].ch[t].second;
            par[v] = u;
            bfs.push_back(v);
        }
    }
    for (int v = 0; v < N; ++v) if (tr[v].isWord) tr[v].sub = 1;
    for (int i = N - 1; i >= 1; --i) {
        int u = bfs[i];
        tr[par[u]].sub += tr[u].sub;
    }

    for (int u = 0; u < N; ++u)
        sort(tr[u].ch.begin(), tr[u].ch.end(),
             [](const pair<char, int>& a, const pair<char, int>& b) {
                 return tr[a.second].sub < tr[b.second].sub;
             });

    long long ans = 0;
    int timer = 0;
    vector<int> posStack;
    struct Ev { int u; bool out; };
    vector<Ev> stk;
    stk.push_back((Ev){0, false});
    while (!stk.empty()) {
        Ev e = stk.back(); stk.pop_back();
        int u = e.u;
        if (e.out) {
            if (tr[u].isWord) posStack.pop_back();
            continue;
        }
        if (u != 0 && tr[u].isWord) {
            ++timer;
            ans += (long long)timer - (posStack.empty() ? 0LL : (long long)posStack.back());
            posStack.push_back(timer);
        }
        stk.push_back((Ev){u, true});
        for (int t = (int)tr[u].ch.size() - 1; t >= 0; --t)
            stk.push_back((Ev){tr[u].ch[t].second, false});
    }
    printf("%lld\n", ans);
    return 0;
}
