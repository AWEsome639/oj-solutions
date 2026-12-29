#include <bits/stdc++.h>
using namespace std;

// LOJ 3866 Mieszanie kolorów
// Count cans that are green: yellow>0 and blue>0 and red==0 after
// m range additions of pigments.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> dy(n + 2, 0), db(n + 2, 0), dr(n + 2, 0);

    for (int i = 0; i < m; ++i) {
        int l, r, k;
        cin >> l >> r >> k;
        if (k == 1) {
            dy[l]++; dy[r + 1]--;
        } else if (k == 2) {
            db[l]++; db[r + 1]--;
        } else {
            dr[l]++; dr[r + 1]--;
        }
    }

    int y = 0, b = 0, r = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        y += dy[i];
        b += db[i];
        r += dr[i];
        if (y > 0 && b > 0 && r == 0) ++ans;
    }

    cout << ans << '\n';
    return 0;
}
