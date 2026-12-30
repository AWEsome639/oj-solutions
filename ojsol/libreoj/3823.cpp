#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> fa;
vector<int> sz;
vector<int> cnt;

void rebuild() {
    fill(sz.begin(), sz.end(), 1);
    for (int x = n; x >= 2; --x) sz[fa[x]] += sz[x];
    fill(cnt.begin(), cnt.end(), 0);
    for (int x = 1; x <= n; ++x) cnt[sz[x]]++;
}

bool legal(int k) {
    if (n % k != 0) return false;
    long long sum = 0;
    for (int m = k; m <= n; m += k) sum += cnt[m];
    return sum == n / k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    fa.assign(n + 1, 1);
    sz.assign(n + 1, 1);
    cnt.assign(n + 1, 0);
    if (n >= 2) {
        cin >> fa[2];
        for (int x = 3; x <= n; ++x) {
            char c; cin >> c;
            cin >> fa[x];
        }
    }

    for (int step = 0; step < 10; ++step) {
        rebuild();
        vector<int> ans;
        for (int k = 1; k <= n; ++k) if (legal(k)) ans.push_back(k);
        cout << "Case #" << (step + 1) << ":\n";
        for (int k : ans) cout << k << '\n';
        if (step < 9) {
            for (int x = 2; x <= n; ++x) {
                fa[x] = (fa[x] + 19940105) % (x - 1) + 1;
            }
        }
    }
    return 0;
}
