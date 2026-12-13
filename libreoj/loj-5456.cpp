#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<int>> chA, chB;
vector<int> tinA, toutA;
int timerA = 0;

struct Fenwick {
    vector<long long> t;
    Fenwick(int n) : t(n + 2, 0) {}
    void add(int i, long long d) {
        for (; i < (int)t.size(); i += i & -i) t[i] += d;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    void rangeAdd(int l, int r, long long d) {
        add(l, d);
        add(r + 1, -d);
    }
};

void eulerA(int root) {
    vector<int> stk;
    vector<int> idx(N + 1, 0);
    stk.push_back(root);
    tinA[root] = ++timerA;
    while (!stk.empty()) {
        int u = stk.back();
        if (idx[u] < (int)chA[u].size()) {
            int v = chA[u][idx[u]++];
            tinA[v] = ++timerA;
            stk.push_back(v);
        } else {
            toutA[u] = timerA;
            stk.pop_back();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    chA.assign(N + 1, {});
    chB.assign(N + 1, {});
    tinA.assign(N + 1, 0);
    toutA.assign(N + 1, 0);
    int rootA = 0, rootB = 0;
    for (int i = 1; i <= N; i++) {
        int p; cin >> p;
        if (p == 0) rootA = i;
        else chA[p].push_back(i);
    }
    for (int i = 1; i <= N; i++) {
        int p; cin >> p;
        if (p == 0) rootB = i;
        else chB[p].push_back(i);
    }
    eulerA(rootA);
    Fenwick bit(N);
    long long ans = 0;

    vector<int> stk;
    vector<int> idx(N + 1, 0);
    stk.push_back(rootB);
    ans += bit.sum(tinA[rootB]);
    bit.rangeAdd(tinA[rootB], toutA[rootB], 1);
    while (!stk.empty()) {
        int u = stk.back();
        if (idx[u] < (int)chB[u].size()) {
            int v = chB[u][idx[u]++];
            ans += bit.sum(tinA[v]);
            bit.rangeAdd(tinA[v], toutA[v], 1);
            stk.push_back(v);
        } else {
            bit.rangeAdd(tinA[u], toutA[u], -1);
            stk.pop_back();
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(N log N), Memory: O(N)
