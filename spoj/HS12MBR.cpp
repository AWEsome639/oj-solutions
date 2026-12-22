#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        int n;
        while (!(cin >> n)) cin.clear(), cin.ignore(1000, '\n');
        int xmin = INT_MAX, xmax = INT_MIN, ymin = INT_MAX, ymax = INT_MIN;
        for (int i = 0; i < n; ++i) {
            string tp;
            while (!(cin >> tp)) cin.clear(), cin.ignore(1000, '\n');
            if (tp == "p") {
                int x, y;
                cin >> x >> y;
                xmin = min(xmin, x);
                xmax = max(xmax, x);
                ymin = min(ymin, y);
                ymax = max(ymax, y);
            } else if (tp == "c") {
                int x, y, r;
                cin >> x >> y >> r;
                xmin = min(xmin, x - r);
                xmax = max(xmax, x + r);
                ymin = min(ymin, y - r);
                ymax = max(ymax, y + r);
            } else if (tp == "l") {
                int x1, y1, x2, y2;
                cin >> x1 >> y1 >> x2 >> y2;
                xmin = min({xmin, x1, x2});
                xmax = max({xmax, x1, x2});
                ymin = min({ymin, y1, y2});
                ymax = max({ymax, y1, y2});
            }
        }
        cout << xmin << " " << ymin << " " << xmax << " " << ymax << "\n";
    }
    return 0;
}