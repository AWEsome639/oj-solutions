#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
static const int MAXN = 510005;
static int nxt[MAXN][26], term[MAXN], tot;
static vector<int> kids[100005];
static int wp[100005], sub[100005], pos[100005];
int main() {
    int n; if (scanf("%d", &n) != 1) return 1;
    tot = 0; memset(nxt[0], 0, sizeof nxt[0]); term[0] = 0;
    static char buf[MAXN];
    for (int i = 1; i <= n; i++) {
        scanf("%s", buf);
        int len = strlen(buf), p = 0;
        for (int j = len - 1; j >= 0; j--) {
            int c = buf[j] - 'a';
            if (!nxt[p][c]) { ++tot; memset(nxt[tot], 0, sizeof nxt[tot]); term[tot] = 0; nxt[p][c] = tot; }
            p = nxt[p][c];
        }
        term[p] = i;
    }
    for (int i = 0; i <= n; i++) kids[i].clear();
    // DFS over trie carrying nearest terminal ancestor
    vector<int> st, la; st.push_back(0); la.push_back(0);
    while (!st.empty()) {
        int u = st.back(), a = la.back(); st.pop_back(); la.pop_back();
        int ca = a;
        if (u != 0 && term[u]) { wp[term[u]] = a; kids[a].push_back(term[u]); ca = term[u]; }
        for (int c = 0; c < 26; c++) if (nxt[u][c]) { st.push_back(nxt[u][c]); la.push_back(ca); }
    }
    // subtree sizes via reverse BFS order
    vector<int> order, q; q.push_back(0);
    for (size_t h = 0; h < q.size(); h++) {
        int u = q[h]; order.push_back(u);
        for (size_t k = 0; k < kids[u].size(); k++) q.push_back(kids[u][k]);
    }
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i]; sub[u] = 1;
        for (size_t k = 0; k < kids[u].size(); k++) sub[u] += sub[kids[u][k]];
    }
    // preorder DFS, children sorted by subtree size ascending
    long long ans = 0; int rank = 0;
    vector<int> st2; st2.push_back(0); pos[0] = 0;
    while (!st2.empty()) {
        int u = st2.back(); st2.pop_back();
        if (u != 0) { pos[u] = ++rank; ans += (long long)pos[u] - pos[wp[u]]; }
        vector<int> ch = kids[u];
        sort(ch.begin(), ch.end(), [](int a, int b) { return sub[a] < sub[b]; });
        for (int k = (int)ch.size() - 1; k >= 0; k--) st2.push_back(ch[k]);
    }
    printf("%lld\n", ans);
    return 0;
}
