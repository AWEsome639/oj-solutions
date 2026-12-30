#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> b[i];

    vector<int> L(m, -1), R(m, -1);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        if (j < m && a[i] == b[j]) { L[j] = i; ++j; }
    }
    j = m - 1;
    for (int i = n - 1; i >= 0; --i) {
        if (j >= 0 && a[i] == b[j]) { R[j] = i; --j; }
    }

    unordered_map<int, vector<int>> grp;
    for (int t = 0; t < m; ++t) grp[b[t]].push_back(t);

    vector<int> out(n, 0);
    for (int i = 0; i < n; ++i) {
        auto it = grp.find(a[i]);
        if (it == grp.end()) continue;
        const vector<int>& js = it->second; // j 升序
        // left_ok: j==0 or L[j-1] < i ；L 单调不减 -> 可行为 js 前缀
        // 最大前缀下标 p
        int p = -1;
        {
            int l = 0, r = (int)js.size() - 1;
            while (l <= r) {
                int mid = (l + r) / 2;
                int jj = js[mid];
                if (jj == 0 || L[jj-1] < i) { p = mid; l = mid + 1; }
                else r = mid - 1;
            }
        }
        // right_ok: j==m-1 or R[jj+1] > i ；R 单调不增 -> 可行为 js 后缀
        // 最小后缀下标 q
        int q = (int)js.size();
        {
            int l = 0, r = (int)js.size() - 1;
            while (l <= r) {
                int mid = (l + r) / 2;
                int jj = js[mid];
                if (jj == m - 1 || R[jj+1] > i) { q = mid; r = mid - 1; }
                else l = mid + 1;
            }
        }
        out[i] = (p >= q) ? 1 : 0;
    }

    for (int i = 0; i < n; ++i) {
        cout << out[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
