#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<int> hgt;
vector<char> city;
vector<int> par, sz;
vector<char> pumped;

int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    par[b] = a; sz[a] += sz[b];
    pumped[a] = pumped[a] || pumped[b];
}

int main() {
    scanf("%d %d", &R, &C);
    int tot = R * C;
    hgt.resize(tot); city.resize(tot, 0);
    par.resize(tot); sz.assign(tot, 1); pumped.assign(tot, 0);
    vector<int> ord(tot);
    for (int i = 0; i < tot; ++i) {
        int x;
        scanf("%d", &x);
        hgt[i] = abs(x);
        city[i] = x > 0;
        par[i] = i;
        ord[i] = i;
    }
    sort(ord.begin(), ord.end(), [&](int a, int b) { return hgt[a] < hgt[b]; });
    vector<char> active(tot, 0);
    int ans = 0;
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    for (int i = 0; i < tot; ) {
        int j = i;
        while (j < tot && hgt[ord[j]] == hgt[ord[i]]) ++j;
        for (int t = i; t < j; ++t) {
            int idx = ord[t];
            active[idx] = 1;
            int r = idx / C, c = idx % C;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dx[d], nc = c + dy[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int nxt = nr * C + nc;
                if (active[nxt]) unite(idx, nxt);
            }
        }
        for (int t = i; t < j; ++t) {
            int idx = ord[t];
            if (city[idx]) {
                int root = find(idx);
                if (!pumped[root]) {
                    pumped[root] = 1;
                    ++ans;
                }
            }
        }
        i = j;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(R*C log(R*C)), Memory: O(R*C)
