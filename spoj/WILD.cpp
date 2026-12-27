#include <bits/stdc++.h>
using namespace std;

struct Point {
    int a, b, c;
    bool operator<(const Point& other) const {
        return a > other.a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;

        vector<Point> pts(n);
        for (int i = 0; i < n; ++i) {
            cin >> pts[i].a >> pts[i].b >> pts[i].c;
        }

        sort(pts.begin(), pts.end());

        map<int, int> mp; // b -> c, strictly decreasing c
        long long area = 0;
        long long total = 1LL * m * m;
        long long ans = 0;

        int curX = m;
        int idx = 0;

        while (idx < n) {
            int aVal = pts[idx].a;
            if (curX > aVal) {
                ans += 1LL * (curX - aVal) * (total - area);
            }

            // insert all points with same a
            while (idx < n && pts[idx].a == aVal) {
                int b = pts[idx].b;
                int c = pts[idx].c;

                auto it = mp.lower_bound(b);
                if (it != mp.end() && it->second >= c) {
                    // dominated
                    ++idx;
                    continue;
                }

                // remove left neighbors dominated by new point
                if (it != mp.begin()) {
                    auto prevIt = prev(it);
                    while (true) {
                        if (prevIt->second <= c) {
                            int pb = (prevIt == mp.begin()) ? 0 : prev(prevIt)->first;
                            int nb = (it != mp.end()) ? it->first : 0;
                            int nc = (it != mp.end()) ? it->second : 0;
                            area += 1LL * (prevIt->first - pb) * (nc - prevIt->second);
                            auto toErase = prevIt;
                            if (prevIt == mp.begin()) {
                                mp.erase(toErase);
                                break;
                            } else {
                                --prevIt;
                                mp.erase(toErase);
                            }
                        } else {
                            break;
                        }
                    }
                }

                // now insert (b,c)
                int pb = 0;
                if (it != mp.begin()) {
                    auto prevIt = prev(it);
                    pb = prevIt->first;
                }
                int nc = (it != mp.end()) ? it->second : 0;
                area += 1LL * (b - pb) * (c - nc);
                mp[b] = c;

                ++idx;
            }

            curX = aVal;
        }

        ans += 1LL * curX * (total - area);
        cout << ans << "\n";
    }

    return 0;
}
