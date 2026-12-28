#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct FenwickMin {
    int n;
    vector<int> bit;
    FenwickMin(int n) : n(n), bit(n + 1, INF) {}
    void update(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) {
            if (val < bit[idx]) bit[idx] = val;
        }
    }
    int query(int idx) {
        int res = INF;
        for (; idx > 0; idx -= idx & -idx) {
            if (bit[idx] < res) res = bit[idx];
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<tuple<int,int,int>> v(n);
        for (int i = 0; i < n; ++i) {
            int a, b, c;
            cin >> a >> b >> c;
            v[i] = make_tuple(a, b, c);
        }
        sort(v.begin(), v.end());

        FenwickMin fw(n);
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int a, b, c;
            tie(a, b, c) = v[i];
            int mn = fw.query(b - 1);
            if (mn > c) {
                ++ans;
            }
            fw.update(b, c);
        }
        cout << ans << "\n";
    }
    return 0;
}
