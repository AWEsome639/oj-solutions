#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a[4];
    for (int i = 0; i < 4; ++i) if (!(cin >> a[i])) return 0;
    for (int add = 1; add <= 13; ++add) {
        int cnt[14] = {0};
        for (int i = 0; i < 4; ++i) ++cnt[a[i]];
        ++cnt[add];
        vector<int> v;
        for (int x = 1; x <= 13; ++x) if (cnt[x] > 0) v.push_back(cnt[x]);
        sort(v.begin(), v.end());
        if (v.size() == 2 && v[0] == 2 && v[1] == 3) {
            cout << "Yes\n";
            return 0;
        }
    }
    cout << "No\n";
    return 0;
}
