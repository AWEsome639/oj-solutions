#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

long long leapsUntil(int y) {
    return y / 4 - y / 100 + y / 400;
}

long long dateIndex(int d, int m, int y) {
    static int cum[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    long long res = (long long)(y - 1900) * 365;
    res += leapsUntil(y - 1) - leapsUntil(1899);
    res += cum[m - 1];
    if (m > 2 && isLeap(y)) {
        res++;
    }
    res += d - 1;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        long long daysCount = 0;
        long long totalConsumption = 0;

        int pd, pm, py;
        long long pc;
        cin >> pd >> pm >> py >> pc;

        for (int i = 1; i < n; i++) {
            int d, m, y;
            long long c;
            cin >> d >> m >> y >> c;

            long long diff = dateIndex(d, m, y) - dateIndex(pd, pm, py);
            if (diff == 1) {
                daysCount++;
                totalConsumption += c - pc;
            }

            pd = d;
            pm = m;
            py = y;
            pc = c;
        }

        cout << daysCount << " " << totalConsumption << "\n";
    }

    return 0;
}
