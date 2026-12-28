#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 20005;
int parent[MAXN];
long long dist[MAXN];

int find(int x) {
    if (parent[x] == x) return x;
    int p = parent[x];
    int r = find(p);
    dist[x] += dist[p];
    parent[x] = r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        for (int i = 1; i <= N; ++i) {
            parent[i] = i;
            dist[i] = 0;
        }

        char op;
        while (cin >> op) {
            if (op == 'O') break;
            if (op == 'E') {
                int i;
                cin >> i;
                find(i);
                cout << dist[i] << '\n';
            } else if (op == 'I') {
                int i, j;
                cin >> i >> j;
                int ri = find(i);
                int rj = find(j);
                // i is root of its cluster, j is in another cluster
                // link ri to j
                parent[ri] = j;
                dist[ri] = abs(i - j) % 1000;
            }
        }
    }

    return 0;
}
