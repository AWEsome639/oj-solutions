#include <bits/stdc++.h>
using namespace std;

// ABC315 C: choose two cups.
// Different flavors: the best pair is the globally tastiest cup plus the
// tastiest cup of a different flavor.
// Same flavor: for each flavor keep its two largest deliciousness values s>=t;
// satisfaction is s + t/2.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> best1(N + 1, 0), best2(N + 1, 0);
    vector<pair<long long, int>> cups;
    cups.reserve(N);
    for (int i = 0; i < N; ++i) {
        int f;
        long long s;
        cin >> f >> s;
        cups.emplace_back(s, f);
        if (s >= best1[f]) {
            best2[f] = best1[f];
            best1[f] = s;
        } else if (s > best2[f]) {
            best2[f] = s;
        }
    }
    long long ans = 0;
    for (int f = 1; f <= N; ++f) {
        if (best2[f] > 0) ans = max(ans, best1[f] + best2[f] / 2);
    }
    sort(cups.begin(), cups.end(), [](const pair<long long, int>& a, const pair<long long, int>& b) {
        return a.first > b.first;
    });
    for (int i = 1; i < N; ++i) {
        if (cups[i].second != cups[0].second) {
            ans = max(ans, cups[0].first + cups[i].first);
            break;
        }
    }
    cout << ans << '\n';
    return 0;
}
