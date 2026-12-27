#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, R;
    while (cin >> H >> R) {
        if (H == 0 && R == 0) break;

        vector<int> deg(H + 1, 0);
        for (int i = 0; i < R; ++i) {
            int a, b;
            cin >> a >> b;
            deg[a]++;
            deg[b]++;
        }

        vector<int> d(deg.begin() + 1, deg.end());
        sort(d.begin(), d.end(), greater<int>());

        int m = 0;
        for (int i = 0; i < H; ++i) {
            if (d[i] >= i) {
                m = i + 1;
            } else {
                break;
            }
        }

        long long left = 0;
        for (int i = 0; i < m; ++i) {
            left += d[i];
        }

        long long right = 1LL * m * (m - 1);
        for (int i = m; i < H; ++i) {
            right += d[i];
        }

        cout << (left == right ? "Y" : "N") << '\n';
    }

    return 0;
}
