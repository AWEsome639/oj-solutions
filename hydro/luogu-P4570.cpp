#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<long long, long long>> ore(n);
    for (int i = 0; i < n; ++i) {
        cin >> ore[i].first >> ore[i].second;
    }

    // Greedy: take ores with larger magic value first.
    sort(ore.begin(), ore.end(), [](const pair<long long, long long>& a,
                                    const pair<long long, long long>& b) {
        return a.second > b.second;
    });

    unsigned long long basis[64] = {0};
    long long answer = 0;

    for (int i = 0; i < n; ++i) {
        unsigned long long x = (unsigned long long)ore[i].first;

        for (int bit = 63; bit >= 0; --bit) {
            if (((x >> bit) & 1ULL) == 0) continue;

            if (basis[bit] == 0) {
                basis[bit] = x;
                answer += ore[i].second;
                break;
            }

            x ^= basis[bit];
        }
    }

    cout << answer << '\n';
    return 0;
}
