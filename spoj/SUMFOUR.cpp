#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n), b(n), c(n), d(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i] >> c[i] >> d[i];
    }

    vector<int> sums;
    sums.reserve(static_cast<size_t>(n) * n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            sums.push_back(a[i] + b[j]);
        }
    }

    sort(sums.begin(), sums.end());

    long long answer = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int target = -(c[i] + d[j]);
            auto range = equal_range(sums.begin(), sums.end(), target);
            answer += range.second - range.first;
        }
    }

    cout << answer << '\n';
    return 0;
}
