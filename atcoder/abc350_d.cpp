#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    
    vector<int> parent(N + 1);
    vector<int> sz(N + 1, 1);
    for (int i = 1; i <= N; i++) parent[i] = i;
    
    function<int(int)> find = [&](int x) -> int {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    };
    
    auto unite = [&](int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    };
    
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        unite(a, b);
    }
    
    long long ans = 0;
    for (int i = 1; i <= N; i++) {
        if (find(i) == i) {
            long long s = sz[i];
            ans += s * (s - 1) / 2;
        }
    }
    
    ans -= M;
    printf("%lld\n", ans);
    
    return 0;
}
