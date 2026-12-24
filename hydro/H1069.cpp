#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
struct Node { int len; int cnt; };
Node mergeNode(const Node &a, const Node &b) {
    if (a.len != b.len) return a.len > b.len ? a : b;
    if (a.len == 0) return {0, 1};
    return {a.len, (a.cnt + b.cnt) % MOD};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n), b;
    for (int i = 0; i < n; ++i) { cin >> a[i]; b.push_back(a[i]); }
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int m = (int)b.size();
    vector<Node> bit(m + 1, {0, 1});
    auto query = [&](int idx) {
        Node res = {0, 1};
        for (; idx > 0; idx -= idx & -idx) res = mergeNode(res, bit[idx]);
        return res;
    };
    auto update = [&](int idx, Node val) {
        for (; idx <= m; idx += idx & -idx) bit[idx] = mergeNode(bit[idx], val);
    };
    for (int i = 0; i < n; ++i) {
        int pos = (int)(lower_bound(b.begin(), b.end(), a[i]) - b.begin()) + 1;
        Node q = query(pos - 1);
        Node cur = {q.len + 1, q.cnt};
        update(pos, cur);
    }
    Node ans = query(m);
    cout << ans.len << "\n" << ans.cnt % MOD << "\n";
    return 0;
}
