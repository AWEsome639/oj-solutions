#include <iostream>
#include <vector>
#include <set>
#include <utility>
#include <algorithm>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n) { p.resize(n); for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) p[a] = b; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    DSU dsu(N);
    for (int i = 0; i < M; i++) {
        int u, v; cin >> u >> v;
        dsu.unite(u - 1, v - 1);
    }
    int K; cin >> K;
    set<pair<int,int>> bad;
    for (int i = 0; i < K; i++) {
        int x, y; cin >> x >> y;
        int a = dsu.find(x - 1), b = dsu.find(y - 1);
        if (a == b) continue;
        if (a > b) swap(a, b);
        bad.insert(make_pair(a, b));
    }
    int Q; cin >> Q;
    for (int i = 0; i < Q; i++) {
        int p, q; cin >> p >> q;
        int a = dsu.find(p - 1), b = dsu.find(q - 1);
        if (a == b) { cout << "Yes\n"; continue; }
        if (a > b) swap(a, b);
        cout << (bad.count(make_pair(a, b)) ? "No\n" : "Yes\n");
    }
    return 0;
}
