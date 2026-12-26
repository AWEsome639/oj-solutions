#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int V = 2 * N;
    vector<int> parent(V), sz(V, 1);
    iota(parent.begin(), parent.end(), 0);

    auto find_root = [&](int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    auto unite = [&](int a, int b) {
        int ra = find_root(a), rb = find_root(b);
        if (ra == rb) return;
        if (sz[ra] < sz[rb]) swap(ra, rb);
        parent[rb] = ra;
        sz[ra] += sz[rb];
    };

    for (int i = 0; i < N; i++) {
        unite(2 * i, 2 * i + 1);
    }

    vector<char> tied(V, false);
    for (int i = 0; i < M; i++) {
        int a, c;
        char b, d;
        cin >> a >> b >> c >> d;
        a--; c--;
        int u = 2 * a + (b == 'B' ? 1 : 0);
        int v = 2 * c + (d == 'B' ? 1 : 0);
        unite(u, v);
        tied[u] = true;
        tied[v] = true;
    }

    vector<int> tiecnt(V, 0);
    for (int i = 0; i < V; i++) {
        if (tied[i]) tiecnt[find_root(i)]++;
    }

    long long cyc = 0, noncyc = 0;
    for (int i = 0; i < V; i++) {
        if (find_root(i) != i) continue;
        if (tiecnt[i] == sz[i]) cyc++;
        else noncyc++;
    }

    cout << cyc << " " << noncyc << "\n";
    return 0;
}
