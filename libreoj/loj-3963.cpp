#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int> > adj, children;
vector<int> parent_, uni;
vector<long long> mass, combinedMass, combinedCombinedMass;
long long answer = 0;

int find(int u) {
    if (uni[u] != uni[uni[u]]) uni[u] = find(uni[u]);
    return uni[u];
}

void update(int u, long long delta) {
    int p = parent_[u];
    answer += 2LL * (combinedMass[p] - mass[u]) * delta;
    combinedMass[p] += delta;
    if (p != n) {
        int a = find(p);
        answer += 2LL * mass[a] * delta;
        combinedCombinedMass[a] += delta;
    }
    answer += 2LL * combinedCombinedMass[u] * delta;
    answer -= (mass[u] + 1LL) * mass[u] * (mass[u] - 1LL);
    mass[u] += delta;
    answer += (mass[u] + 1LL) * mass[u] * (mass[u] - 1LL);
}

void mergeNode(int u) {
    int p = parent_[u];
    int a = find(p);
    combinedMass[p] -= mass[u];
    answer -= 2LL * combinedMass[p] * mass[u];
    combinedCombinedMass[a] -= mass[u];
    answer -= 2LL * mass[a] * mass[u];
    answer -= 2LL * mass[u] * combinedCombinedMass[u];
    answer += 2LL * mass[a] * combinedCombinedMass[u];
    combinedCombinedMass[a] += combinedCombinedMass[u];
    answer -= (mass[u] + 1LL) * mass[u] * (mass[u] - 1LL);
    update(a, mass[u]);
    uni[u] = a;
}

int main() {
    scanf("%d", &n);
    adj.resize(n + 1);
    children.resize(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b; scanf("%d %d", &a, &b);
        adj[a].push_back(b); adj[b].push_back(a);
    }
    parent_.assign(n + 1, 0);
    // iterative DFS rooted at n
    vector<int> stk; stk.push_back(n);
    parent_[n] = 0;
    vector<int> it(n + 1, 0);
    while (!stk.empty()) {
        int u = stk.back();
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == parent_[u]) continue;
            parent_[v] = u;
            children[u].push_back(v);
            stk.push_back(v);
        } else {
            stk.pop_back();
        }
    }
    uni.resize(n + 1);
    mass.assign(n + 1, 0);
    combinedMass.assign(n + 2, 0);
    combinedCombinedMass.assign(n + 1, 0);
    for (int a = 1; a < n; ++a) uni[a] = a;

    for (int a = 1; a < n; ++a) update(a, 1);
    printf("%lld\n", answer);
    for (int a = 1; a < n; ++a) {
        for (int b : children[a]) mergeNode(b);
        update(find(a), -1);
        printf("%lld\n", answer);
    }
    return 0;
}
// Time: O(N alpha(N)), Memory: O(N)
