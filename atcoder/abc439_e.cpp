#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<pair<long long, long long>> seg(N);
    for (int i = 0; i < N; ++i) {
        cin >> seg[i].first >> seg[i].second;
    }

    sort(seg.begin(), seg.end(), [](const pair<long long, long long>& x,
                                    const pair<long long, long long>& y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second > y.second;
    });

    vector<long long> tails;
    for (const auto& p : seg) {
        long long b = p.second;
        auto it = lower_bound(tails.begin(), tails.end(), b);
        if (it == tails.end()) {
            tails.push_back(b);
        } else {
            *it = b;
        }
    }

    cout << tails.size() << '\n';
    return 0;
}
