#include <bits/stdc++.h>
using namespace std;

// ABC383 B: choose two distinct floor cells as humidifiers.
// A cell is humidified iff its Manhattan distance to at least one humidifier
// is <= D; desks do not block humidity, so simply test the distance directly.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W, D;
    cin >> H >> W >> D;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    vector<pair<int, int>> floors;
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            if (S[i][j] == '.') floors.emplace_back(i, j);

    int n = (int)floors.size();
    int ans = 0;
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            int cnt = 0;
            for (const auto& cell : floors) {
                int x = cell.first, y = cell.second;
                int da = abs(x - floors[a].first) + abs(y - floors[a].second);
                int db = abs(x - floors[b].first) + abs(y - floors[b].second);
                if (min(da, db) <= D) ++cnt;
            }
            ans = max(ans, cnt);
        }
    }
    cout << ans << '\n';
    return 0;
}
