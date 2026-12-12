#include <bits/stdc++.h>
using namespace std;

static const int MAXL = 100005;
static const int MAXS = 200005;

int snxt[MAXS][26];
int slink[MAXS];
int slen[MAXS];
int samCnt;
set<int> *sdoc[MAXS];

int trie[MAXL][26];
int trieCnt;
int samOfTrie[MAXL];

int cntDoc[MAXS];
int bestLen[MAXS];

int samNew() {
    memset(snxt[samCnt], 0, sizeof(snxt[samCnt]));
    slink[samCnt] = -1;
    slen[samCnt] = 0;
    sdoc[samCnt] = new set<int>();
    return samCnt++;
}

int insG(int last, int c) {
    if (snxt[last][c]) {
        int p = last;
        int q = snxt[p][c];
        if (slen[q] == slen[p] + 1) return q;
        int cl = samNew();
        slen[cl] = slen[p] + 1;
        memcpy(snxt[cl], snxt[q], sizeof(snxt[q]));
        slink[cl] = slink[q];
        while (p != -1 && snxt[p][c] == q) {
            snxt[p][c] = cl;
            p = slink[p];
        }
        slink[q] = cl;
        return cl;
    }
    int cur = samNew();
    slen[cur] = slen[last] + 1;
    int p = last;
    while (p != -1 && !snxt[p][c]) {
        snxt[p][c] = cur;
        p = slink[p];
    }
    if (p == -1) {
        slink[cur] = 0;
    } else {
        int q = snxt[p][c];
        if (slen[p] + 1 == slen[q]) {
            slink[cur] = q;
        } else {
            int cl = samNew();
            slen[cl] = slen[p] + 1;
            memcpy(snxt[cl], snxt[q], sizeof(snxt[q]));
            slink[cl] = slink[q];
            while (p != -1 && snxt[p][c] == q) {
                snxt[p][c] = cl;
                p = slink[p];
            }
            slink[q] = cl;
            slink[cur] = cl;
        }
    }
    return cur;
}

int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<string> str(n);
    for (int i = 0; i < n; ++i) cin >> str[i];

    trieCnt = 1;
    memset(trie[0], 0, sizeof(trie[0]));
    for (int i = 0; i < n; ++i) {
        int u = 0;
        for (size_t j = 0; j < str[i].size(); ++j) {
            int c = str[i][j] - 'a';
            if (!trie[u][c]) {
                memset(trie[trieCnt], 0, sizeof(trie[trieCnt]));
                trie[u][c] = trieCnt++;
            }
            u = trie[u][c];
        }
    }

    samCnt = 0;
    samNew();

    vector<int> bfs;
    bfs.reserve(trieCnt);
    bfs.push_back(0);
    samOfTrie[0] = 0;
    for (size_t qi = 0; qi < bfs.size(); ++qi) {
        int u = bfs[qi];
        for (int c = 0; c < 26; ++c) {
            int v = trie[u][c];
            if (!v) continue;
            samOfTrie[v] = insG(samOfTrie[u], c);
            bfs.push_back(v);
        }
    }

    for (int i = 0; i < n; ++i) {
        int u = 0;
        for (size_t j = 0; j < str[i].size(); ++j) {
            u = trie[u][str[i][j] - 'a'];
            sdoc[samOfTrie[u]]->insert(i);
        }
    }

    int maxLen = 0;
    for (int u = 0; u < samCnt; ++u) maxLen = max(maxLen, slen[u]);
    vector<int> bkt(maxLen + 1, 0);
    vector<int> order(samCnt);
    for (int u = 0; u < samCnt; ++u) bkt[slen[u]]++;
    for (int i = 1; i <= maxLen; ++i) bkt[i] += bkt[i - 1];
    for (int u = samCnt - 1; u >= 0; --u) order[--bkt[slen[u]]] = u;

    for (int idx = samCnt - 1; idx >= 0; --idx) {
        int u = order[idx];
        cntDoc[u] = (int)sdoc[u]->size();
        if (u != 0) {
            int v = slink[u];
            if (sdoc[u]->size() > sdoc[v]->size()) swap(sdoc[u], sdoc[v]);
            for (set<int>::iterator it = sdoc[u]->begin(); it != sdoc[u]->end(); ++it) {
                sdoc[v]->insert(*it);
            }
            sdoc[u]->clear();
        }
    }

    for (int idx = 0; idx < samCnt; ++idx) {
        int u = order[idx];
        bestLen[u] = (cntDoc[u] >= k) ? slen[u] : 0;
        if (u != 0 && bestLen[slink[u]] > bestLen[u]) bestLen[u] = bestLen[slink[u]];
    }

    string out;
    out.reserve((size_t)n * 8 + 8);
    for (int i = 0; i < n; ++i) {
        int u = 0;
        long long ans = 0;
        for (size_t j = 0; j < str[i].size(); ++j) {
            u = snxt[u][str[i][j] - 'a'];
            ans += bestLen[u];
        }
        if (i) out.push_back(' ');
        out += to_string(ans);
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
