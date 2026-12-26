#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<pair<int,int>> cells(N);
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &cells[i].first, &cells[i].second);
    }
    map<pair<int,int>, int> idx;
    for (int i = 0; i < N; i++) {
        idx[cells[i]] = i;
    }
    vector<int> parent(N);
    for (int i = 0; i < N; i++) parent[i] = i;
    function<int(int)> find = [&](int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    };
    auto unite = [&](int a, int b) {
        a = find(a); b = find(b);
        if (a != b) parent[a] = b;
    };
    int dx[6] = {-1, -1, 0, 0, 1, 1};
    int dy[6] = {-1, 0, -1, 1, 0, 1};
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < 6; k++) {
            pair<int,int> nb = {cells[i].first + dx[k], cells[i].second + dy[k]};
            auto it = idx.find(nb);
            if (it != idx.end()) {
                unite(i, it->second);
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < N; i++) {
        if (find(i) == i) ans++;
    }
    printf("%d\n", ans);
    return 0;
}
