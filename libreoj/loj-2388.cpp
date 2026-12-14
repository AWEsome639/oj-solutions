#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;
const int MAXN = 200005;

int len_[MAXN], link_[MAXN], nxt[MAXN][ALPHA], own[MAXN];
int sz, last;

void init() {
    sz = 1;
    len_[0] = 0; link_[0] = -1; own[0] = -1;
    for (int i = 0; i < ALPHA; i++) nxt[0][i] = -1;
}

// generalized SAM insertion (OI-wiki): if last already has transition c, reuse/split, no new cur
int extend(int last, int c) {
    if (nxt[last][c] != -1) {
        int p = last, q = nxt[p][c];
        if (len_[q] == len_[p] + 1) return q;
        int clone = sz++;
        len_[clone] = len_[p] + 1; own[clone] = -1;
        for (int i = 0; i < ALPHA; i++) nxt[clone][i] = nxt[q][i];
        while (p != -1 && nxt[p][c] == q) { nxt[p][c] = clone; p = link_[p]; }
        link_[clone] = link_[q]; link_[q] = clone;
        return clone;
    }
    int cur = sz++;
    len_[cur] = len_[last] + 1; own[cur] = -1;
    for (int i = 0; i < ALPHA; i++) nxt[cur][i] = -1;
    int p = last;
    while (p != -1 && nxt[p][c] == -1) { nxt[p][c] = cur; p = link_[p]; }
    if (p == -1) link_[cur] = 0;
    else {
        int q = nxt[p][c];
        if (len_[q] == len_[p] + 1) link_[cur] = q;
        else {
            int clone = sz++;
            len_[clone] = len_[p] + 1; own[clone] = -1;
            for (int i = 0; i < ALPHA; i++) nxt[clone][i] = nxt[q][i];
            while (p != -1 && nxt[p][c] == q) { nxt[p][c] = clone; p = link_[p]; }
            link_[clone] = link_[q]; link_[q] = link_[cur] = clone;
        }
    }
    return cur;
}

static char buf[1000006];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    init();
    vector<long long> ans(n, 0);
    // pass 1: build generalized SAM and mark the states visited by each string
    vector<vector<int> > path(n);
    for (int id = 0; id < n; id++) {
        scanf("%s", buf);
        int cur = 0;
        path[id].reserve(strlen(buf));
        for (char *p = buf; *p; p++) {
            cur = extend(cur, (*p) - 'a');
            int &o = own[cur];
            if (o == -1) o = id;
            else if (o != id) o = -2;
            path[id].push_back(cur);
        }
    }
    // counting sort by len, then merge owner up the link tree in decreasing len
    vector<int> cnt(sz + 1, 0), order(sz);
    for (int i = 0; i < sz; i++) cnt[len_[i]]++;
    for (int i = 1; i <= sz; i++) cnt[i] += cnt[i - 1];
    for (int i = sz - 1; i >= 0; i--) order[--cnt[len_[i]]] = i;
    for (int i = sz - 1; i >= 1; i--) {
        int v = order[i], u = link_[v];
        if (u <= 0) continue;
        if (own[v] == -2) own[u] = -2;
        else if (own[v] >= 0) {
            if (own[u] == -1) own[u] = own[v];
            else if (own[u] != own[v]) own[u] = -2;
        }
    }
    for (int v = 1; v < sz; v++)
        if (own[v] >= 0) ans[own[v]] += len_[v] - len_[link_[v]];
    for (int i = 0; i < n; i++) printf("%lld\n", ans[i]);
    return 0;
}
