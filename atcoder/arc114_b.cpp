#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> f(N), indeg(N, 0);
    for (int i = 0; i < N; i++) { cin >> f[i]; f[i]--; indeg[f[i]]++; }
    vector<char> removed(N, 0);
    vector<int> stk;
    for (int i = 0; i < N; i++) if (indeg[i] == 0) stk.push_back(i);
    while (!stk.empty()) {
        int v = stk.back(); stk.pop_back();
        removed[v] = 1;
        int u = f[v];
        if (--indeg[u] == 0) stk.push_back(u);
    }
    long long cycles = 0;
    vector<char> seen(N, 0);
    for (int i = 0; i < N; i++) {
        if (removed[i] || seen[i]) continue;
        cycles++;
        int v = i;
        while (!seen[v]) { seen[v] = 1; v = f[v]; }
    }
    long long ans = 1;
    for (long long i = 0; i < cycles; i++) ans = ans * 2 % MOD;
    ans = (ans - 1 + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
