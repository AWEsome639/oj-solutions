#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    long long Sx, Sy;
    cin >> N >> M >> Sx >> Sy;

    map<long long, set<long long>> byX, byY;
    for (int i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;
        byX[x].insert(y);
        byY[y].insert(x);
    }

    long long x = Sx, y = Sy;
    long long visited = 0;

    for (int i = 0; i < M; i++) {
        char d;
        long long c;
        cin >> d >> c;

        if (d == 'L' || d == 'R') {
            long long nx = (d == 'L') ? x - c : x + c;
            long long lo = min(x, nx), hi = max(x, nx);
            auto itRow = byY.find(y);
            if (itRow != byY.end()) {
                auto &s = itRow->second;
                auto it = s.lower_bound(lo);
                while (it != s.end() && *it <= hi) {
                    long long hx = *it;
                    it = s.erase(it);
                    auto itCol = byX.find(hx);
                    if (itCol != byX.end()) {
                        itCol->second.erase(y);
                        if (itCol->second.empty()) byX.erase(itCol);
                    }
                    visited++;
                }
                if (s.empty()) byY.erase(itRow);
            }
            x = nx;
        } else {
            long long ny = (d == 'D') ? y - c : y + c;
            long long lo = min(y, ny), hi = max(y, ny);
            auto itCol = byX.find(x);
            if (itCol != byX.end()) {
                auto &s = itCol->second;
                auto it = s.lower_bound(lo);
                while (it != s.end() && *it <= hi) {
                    long long hy = *it;
                    it = s.erase(it);
                    auto itRow = byY.find(hy);
                    if (itRow != byY.end()) {
                        itRow->second.erase(x);
                        if (itRow->second.empty()) byY.erase(itRow);
                    }
                    visited++;
                }
                if (s.empty()) byX.erase(itCol);
            }
            y = ny;
        }
    }

    cout << x << " " << y << " " << visited << "\n";
    return 0;
}
