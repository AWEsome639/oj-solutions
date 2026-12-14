#include <bits/stdc++.h>
using namespace std;

int R, S, Q;
vector<int> col, par;
vector<vector<int>> nb;

int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    scanf("%d %d", &R, &S);
    int N = R * S;
    col.resize(N);
    par.resize(N);
    for (int i = 0; i < N; ++i) { scanf("%d", &col[i]); par[i] = i; }

    auto neighbors = [&](int id, vector<int> &out) {
        int r = id / S, s = id % S;
        if (s > 0) out.push_back(id - 1);
        if (s < S - 1) out.push_back(id + 1);
        if (r > 0) out.push_back(id - S);
        if (r < R - 1) out.push_back(id + S);
    };

    for (int i = 0; i < N; ++i) {
        vector<int> ns;
        neighbors(i, ns);
        for (int q : ns) {
            if (q > i && col[q] == col[i]) {
                int ri = find(i), rq = find(q);
                if (ri != rq) par[rq] = ri;
            }
        }
    }

    nb.resize(N);
    for (int i = 0; i < N; ++i) {
        int ri = find(i);
        vector<int> ns;
        neighbors(i, ns);
        for (int q : ns) {
            if (find(q) != ri) nb[ri].push_back(q);
        }
    }

    scanf("%d", &Q);
    while (Q--) {
        int r, s, c;
        scanf("%d %d %d", &r, &s, &c);
        int rt = find((r - 1) * S + (s - 1));
        if (col[rt] == c) continue;
        vector<int> victims;
        for (int q : nb[rt]) {
            int r2 = find(q);
            if (r2 != rt && col[r2] == c) victims.push_back(r2);
        }
        for (int r2 : victims) {
            if (find(r2) == rt) continue;
            if (nb[rt].size() < nb[r2].size()) swap(nb[rt], nb[r2]);
            for (int x : nb[r2]) nb[rt].push_back(x);
            par[r2] = rt;
        }
        col[rt] = c;
        vector<int> nw;
        for (int q : nb[rt]) {
            if (find(q) != rt) nw.push_back(q);
        }
        nb[rt].swap(nw);
    }

    for (int r = 1; r <= R; ++r) {
        for (int s = 1; s <= S; ++s) {
            printf("%d%c", col[find((r - 1) * S + (s - 1))], s == S ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N)
