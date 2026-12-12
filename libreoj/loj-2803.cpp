#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

struct Edge {
    int u, v;
    long long w;
};

int main() {
    int N, M, P, Q;
    if (scanf("%d %d %d %d", &N, &M, &P, &Q) != 4) return 0;

    vector<Edge> flights(P), ports(Q);
    long long total = 0;

    for (int i = 0; i < P; i++) {
        int a, b;
        long long c;
        scanf("%d %d %lld", &a, &b, &c);
        flights[i] = {a - 1, b - 1, c};
        total += c * (long long)N;
    }
    for (int i = 0; i < Q; i++) {
        int x, y;
        long long z;
        scanf("%d %d %lld", &x, &y, &z);
        ports[i] = {x - 1, y - 1, z};
        total += z * (long long)M;
    }

    sort(flights.begin(), flights.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });
    sort(ports.begin(), ports.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    DSU city(M), planet(N);
    int cityComp = M, planetComp = N;
    long long mst = 0;

    size_t i = 0, j = 0;
    while (i < flights.size() || j < ports.size()) {
        bool takeFlight;
        if (i == flights.size()) takeFlight = false;
        else if (j == ports.size()) takeFlight = true;
        else takeFlight = flights[i].w <= ports[j].w;

        if (takeFlight) {
            Edge e = flights[i++];
            if (city.unite(e.u, e.v)) {
                mst += e.w * (long long)planetComp;
                cityComp--;
            }
        } else {
            Edge e = ports[j++];
            if (planet.unite(e.u, e.v)) {
                mst += e.w * (long long)cityComp;
                planetComp--;
            }
        }
    }

    printf("%lld\n", total - mst);
    return 0;
}
