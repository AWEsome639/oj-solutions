#include <bits/stdc++.h>
using namespace std;

int parent[200005];

int find(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    string s, t;
    cin >> s >> t;
    for (int i = 1; i <= n; i++) parent[i] = i;
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        int ra = find(a), rb = find(b);
        if (ra != rb) parent[ra] = rb;
    }
    vector<array<int, 26>> cs(n + 1), ct(n + 1);
    for (int i = 1; i <= n; i++) {
        int r = find(i);
        cs[r][s[i - 1] - 'a']++;
        ct[r][t[i - 1] - 'a']++;
    }
    bool ok = true;
    for (int i = 1; i <= n && ok; i++) {
        if (find(i) != i) continue;
        for (int c = 0; c < 26; c++) {
            if (cs[i][c] != ct[i][c]) { ok = false; break; }
        }
    }
    printf(ok ? "Yes\n" : "No\n");
    return 0;
}
// Time: O((N+M) alpha(N)), Memory: O(N)
