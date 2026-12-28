#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string ans;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        if (n % 4 != 2) {
            ans += '1';
            continue;
        }
        // n % 4 == 2
        bool dup = false;
        unordered_map<int,int> cnt;
        for (int x : a) {
            cnt[x]++;
            if (cnt[x] >= 2) dup = true;
        }
        if (dup) {
            ans += '1';
            continue;
        }
        // all distinct, compute inversion parity
        long long inv = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (a[i] > a[j]) inv++;
            }
        }
        ans += (inv % 2 == 0) ? '1' : '0';
    }
    cout << ans << '\n';
    return 0;
}
