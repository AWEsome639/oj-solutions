#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, T;
    if (scanf("%d %d", &n, &T) != 2) return 0;
    vector<int> L(n + 1), R(n + 1), a(n + 1);
    for (int i = 1; i <= n; i++) {
        scanf("%d %d %d", &L[i], &R[i], &a[i]);
    }
    int size = 1;
    while (size < n) size <<= 1;
    vector<vector<int>> seg(2 * size);
    for (int i = 1; i <= n; i++) {
        int l = L[i] - 1 + size;
        int r = R[i] - 1 + size;
        while (l <= r) {
            if (l & 1) { seg[l].push_back(i); l++; }
            if (!(r & 1)) { seg[r].push_back(i); r--; }
            l >>= 1; r >>= 1;
        }
    }
    vector<vector<int>> bucket(n + 1);
    for (int j = 1; j <= n; j++) {
        bucket[a[j]].push_back(j);
    }
    vector<int> dist(n + 1, -1);
    queue<int> q;
    dist[T] = 0;
    q.push(T);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        int dx = dist[x];
        for (size_t bi = 0; bi < bucket[x].size(); bi++) {
            int j = bucket[x][bi];
            int node = j - 1 + size;
            while (node >= 1) {
                vector<int> &v = seg[node];
                for (size_t k = 0; k < v.size(); k++) {
                    int id = v[k];
                    if (dist[id] == -1) {
                        dist[id] = dx + 1;
                        q.push(id);
                    }
                }
                v.clear();
                node >>= 1;
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        printf("%d\n", dist[i]);
    }
    return 0;
}
