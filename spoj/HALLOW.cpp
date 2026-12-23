#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c, n;
    while (cin >> c >> n) {
        if (c == 0 && n == 0) break;

        vector<int> first(c, -1);
        first[0] = 0;

        int pref = 0;
        int left = -1, right = -1;

        for (int i = 1; i <= n; ++i) {
            int x;
            cin >> x;

            if (left != -1) continue;

            pref = (pref + x) % c;

            if (first[pref] != -1) {
                left = first[pref] + 1;
                right = i;
            } else {
                first[pref] = i;
            }
        }

        if (left == -1) {
            cout << "no sweets\n";
        } else {
            for (int i = left; i <= right; ++i) {
                if (i > left) cout << ' ';
                cout << i;
            }
            cout << '\n';
        }
    }

    return 0;
}
