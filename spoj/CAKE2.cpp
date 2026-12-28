#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
};

struct Line {
    Point p, d; // point and direction
};

long long cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}

long long cross(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Line> lines(N);
    for (int i = 0; i < N; ++i) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        lines[i].p = {x1, y1};
        lines[i].d = {x2 - x1, y2 - y1};
    }

    long long total = 1; // start with 1 region (empty plane)
    for (int i = 0; i < N; ++i) {
        vector<pair<long long, long long>> fracs; // (num, den) with den > 0
        for (int j = 0; j < i; ++j) {
            const Line& L1 = lines[i];
            const Line& L2 = lines[j];
            long long den = cross(L1.d, L2.d);
            if (den == 0) continue; // parallel

            Point q = L2.p;
            Point p = L1.p;
            Point e = L2.d;
            long long num = (q.x - p.x) * e.y - (q.y - p.y) * e.x;

            // normalize denominator positive
            if (den < 0) {
                den = -den;
                num = -num;
            }
            fracs.emplace_back(num, den);
        }

        // sort by rational value
        sort(fracs.begin(), fracs.end(), [](const pair<long long, long long>& a,
                                            const pair<long long, long long>& b) {
            __int128 lhs = (__int128)a.first * b.second;
            __int128 rhs = (__int128)b.first * a.second;
            if (lhs != rhs) return lhs < rhs;
            return a.second < b.second; // tie-break not needed but stable
        });

        // count unique
        int unique_cnt = 0;
        for (size_t k = 0; k < fracs.size(); ++k) {
            if (k == 0) {
                unique_cnt++;
            } else {
                __int128 lhs = (__int128)fracs[k].first * fracs[k-1].second;
                __int128 rhs = (__int128)fracs[k-1].first * fracs[k].second;
                if (lhs != rhs) unique_cnt++;
            }
        }

        total += unique_cnt + 1;
    }

    cout << total << "\n";
    return 0;
}
