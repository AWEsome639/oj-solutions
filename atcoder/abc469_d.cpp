#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<pair<int, int>> edges(M);
    for (int i = 0; i < M; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    int a = edges[0].first;
    int b = edges[0].second;

    auto count_with = [&](int v) -> long long {
        int c = -1, d = -1;
        for (auto &e : edges) {
            if (e.first != v && e.second != v) {
                c = e.first;
                d = e.second;
                break;
            }
        }
        if (c == -1) return N - 1;

        auto ok = [&](int y) -> bool {
            for (auto &e : edges) {
                if (e.first == v || e.second == v) continue;
                if (e.first != y && e.second != y) return false;
            }
            return true;
        };

        long long res = 0;
        if (c != v && ok(c)) res++;
        if (d != c && d != v && ok(d)) res++;
        return res;
    };

    long long fa = count_with(a);
    long long fb = count_with(b);

    bool ab_valid = true;
    for (auto &e : edges) {
        if (e.first != a && e.second != a && e.first != b && e.second != b) {
            ab_valid = false;
            break;
        }
    }

    long long ans = fa + fb - (ab_valid ? 1 : 0);
    cout << ans << "\n";
    return 0;
}
