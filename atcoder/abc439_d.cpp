#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    unordered_map<long long, array<vector<int>, 3>> groups;
    groups.reserve((size_t)N * 3 + 1);

    for (int idx = 1; idx <= N; ++idx) {
        long long a;
        cin >> a;
        if (a % 7 == 0) groups[a / 7][0].push_back(idx);
        if (a % 5 == 0) groups[a / 5][1].push_back(idx);
        if (a % 3 == 0) groups[a / 3][2].push_back(idx);
    }

    long long ans = 0;

    for (auto &entry : groups) {
        auto &v = entry.second;
        const vector<int> &x = v[0];
        const vector<int> &y = v[1];
        const vector<int> &z = v[2];
        if (x.empty() || y.empty() || z.empty()) continue;

        size_t xi = 0, zi = 0;
        for (int j : y) {
            while (xi < x.size() && x[xi] < j) ++xi;
            while (zi < z.size() && z[zi] < j) ++zi;

            long long lessX = (long long)xi;
            long long lessZ = (long long)zi;
            long long greaterX = (long long)x.size() - lessX;
            long long greaterZ = (long long)z.size() - lessZ;

            ans += lessX * lessZ;
            ans += greaterX * greaterZ;
        }
    }

    cout << ans << '\n';
    return 0;
}
