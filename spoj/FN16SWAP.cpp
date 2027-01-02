// FN16SWAP - Swap Space
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<pair<long long, long long>> d(n);
        for (int i = 0; i < n; i++) {
            scanf("%lld %lld", &d[i].first, &d[i].second);
        }
        vector<pair<long long, long long>> g1, g2;
        for (auto &p : d) {
            if (p.second >= p.first) g1.push_back(p);
            else g2.push_back(p);
        }
        sort(g1.begin(), g1.end(), [](const pair<long long, long long> &x,
                                      const pair<long long, long long> &y) {
            return x.first < y.first;
        });
        sort(g2.begin(), g2.end(), [](const pair<long long, long long> &x,
                                      const pair<long long, long long> &y) {
            return x.second > y.second;
        });
        long long freeSpace = 0, extra = 0;
        for (auto &p : g1) {
            long long a = p.first, b = p.second;
            if (freeSpace < a) { extra += a - freeSpace; freeSpace = a; }
            freeSpace = freeSpace - a + b;
        }
        for (auto &p : g2) {
            long long a = p.first, b = p.second;
            if (freeSpace < a) { extra += a - freeSpace; freeSpace = a; }
            freeSpace = freeSpace - a + b;
        }
        printf("%lld\n", extra);
    }
    return 0;
}
