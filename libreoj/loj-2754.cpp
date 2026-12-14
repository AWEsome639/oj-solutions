#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> A(n), B(n);
    vector<int> id(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i] >> B[i];
        id[i] = i;
    }
    sort(id.begin(), id.end(), [&](int x, int y) { return B[x] > B[y]; });

    set<int> slots;
    for (int i = 1; i <= n; ++i) slots.insert(i);

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int u = id[i];
        auto it = slots.upper_bound(A[u]);
        if (it == slots.end()) {
            ans += B[u];
        } else {
            slots.erase(it);
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
