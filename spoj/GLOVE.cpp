#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    long long A = 0, B = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        A += a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        B += b[i];
    }

    int total = 1 << n;
    vector<pair<long long, long long>> pairs;
    pairs.reserve(total);

    for (int mask = 0; mask < total; ++mask) {
        long long sumA = 0, sumB = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                sumA += a[i];
                sumB += b[i];
            }
        }
        long long C = B - sumB;
        pairs.emplace_back(sumA, C);
    }

    sort(pairs.begin(), pairs.end(), [](const pair<long long, long long>& p1, const pair<long long, long long>& p2) {
        if (p1.first != p2.first) return p1.first > p2.first;
        return p1.second > p2.second;
    });

    long long bestX = -1, bestY = -1;
    long long bestSum = LLONG_MAX;

    long long curMaxC = -1;
    int i = 0;
    int m = pairs.size();

    while (i < m) {
        long long g = pairs[i].first;
        if (g <= 0) break;

        long long groupMaxC = -1;
        int j = i;
        while (j < m && pairs[j].first == g) {
            groupMaxC = max(groupMaxC, pairs[j].second);
            ++j;
        }

        curMaxC = max(curMaxC, groupMaxC);

        long long nextG = 0;
        if (j < m) {
            nextG = pairs[j].first;
        }

        long long x0 = max(1LL, nextG + 1);
        if (x0 <= g && x0 <= A) {
            long long y = curMaxC + 1;
            if (y <= B) {
                long long s = x0 + y;
                if (s < bestSum) {
                    bestSum = s;
                    bestX = x0;
                    bestY = y;
                }
            }
        }

        i = j;
    }

    cout << bestX << "\n" << bestY << "\n";
    return 0;
}
