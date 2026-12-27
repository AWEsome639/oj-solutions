#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> left(n + 1), right(n + 1);
        vector<bool> isChild(n + 1, false);

        for (int i = 1; i <= n; ++i) {
            cin >> left[i] >> right[i];
            if (left[i] != -1) isChild[left[i]] = true;
            if (right[i] != -1) isChild[right[i]] = true;
        }

        int root = -1;
        for (int i = 1; i <= n; ++i) {
            if (!isChild[i]) {
                root = i;
                break;
            }
        }

        vector<int> sz(n + 1, 0);
        function<int(int)> dfs = [&](int u) -> int {
            if (u == -1) return 0;
            sz[u] = 1 + dfs(left[u]) + dfs(right[u]);
            return sz[u];
        };
        dfs(root);

        for (int i = 1; i <= n; ++i) {
            if (i > 1) cout << ' ';
            cout << (1ULL << (sz[i] - 1));
        }
        cout << '\n';
    }

    return 0;
}
