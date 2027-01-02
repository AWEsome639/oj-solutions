#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n) : p(n + 1) { for (int i = 0; i <= n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

int main() {
    int N, M, Q;
    scanf("%d %d %d", &N, &M, &Q);
    vector<tuple<long long,int,int>> es(M);
    for (int i = 0; i < M; i++) {
        int a, b; long long c;
        scanf("%d %d %lld", &a, &b, &c);
        es[i] = make_tuple(c, a, b);
    }
    sort(es.begin(), es.end());
    DSU build(N);
    vector<pair<long long,pair<int,int>>> mst;
    for (int i = 0; i < M; i++) {
        long long c = get<0>(es[i]);
        int a = get<1>(es[i]), b = get<2>(es[i]);
        if (build.unite(a, b)) mst.push_back(make_pair(c, make_pair(a, b)));
    }
    vector<tuple<long long,int,int,int>> qs(Q);
    for (int i = 0; i < Q; i++) {
        int u, v; long long w;
        scanf("%d %d %lld", &u, &v, &w);
        qs[i] = make_tuple(w, u, v, i);
    }
    sort(qs.begin(), qs.end());
    DSU d(N);
    size_t ptr = 0;
    vector<int> ans(Q, 0);
    for (int i = 0; i < Q; i++) {
        long long w = get<0>(qs[i]);
        int u = get<1>(qs[i]), v = get<2>(qs[i]), id = get<3>(qs[i]);
        while (ptr < mst.size() && mst[ptr].first < w) {
            d.unite(mst[ptr].second.first, mst[ptr].second.second);
            ptr++;
        }
        ans[id] = (d.find(u) != d.find(v)) ? 1 : 0;
    }
    for (int i = 0; i < Q; i++) puts(ans[i] ? "Yes" : "No");
    return 0;
}
