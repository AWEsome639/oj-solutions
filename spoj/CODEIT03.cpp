#include <bits/stdc++.h>
using namespace std;

// check whether a year is a leap year in the Gregorian calendar
static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    const int mdays[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const char* names[7] = {"Monday", "Tuesday", "Wednesday", "Thursday",
                            "Friday", "Saturday", "Sunday"};

    while (t--) {
        int d, m, y;
        cin >> d >> m >> y;

        // total days before the given date, counted from 0001-01-01
        long long Y = y - 1;
        long long days = 365LL * Y + Y / 4 - Y / 100 + Y / 400;

        for (int i = 1; i < m; i++) {
            days += mdays[i];
            if (i == 2 && isLeap(y)) days += 1;
        }
        days += d - 1;

        // 0001-01-01 was a Monday, so index 0 means Monday
        cout << names[days % 7] << "\n";
    }
    return 0;
}
