#include <bits/stdc++.h>
using namespace std;

static bool feasible(const string &x, const string &y, int times) {
    if (times == 0) return true;

    int m = (int)x.size();
    int pos = 0;
    int cnt = 0;

    for (char ch : y) {
        if (ch == x[pos]) {
            ++cnt;
            if (cnt == times) {
                cnt = 0;
                ++pos;
                if (pos == m) return true;
            }
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string x, y;
        cin >> x >> y;

        int n = (int)y.size();
        int m = (int)x.size();

        int lo = 0;
        int hi = n / m;

        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (feasible(x, y, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }

        cout << lo << '\n';
    }

    return 0;
}
