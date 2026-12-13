#include <bits/stdc++.h>
using namespace std;

static const int LIMIT = 100000000; /* every possible eight-digit date is below 10^8 */
static unsigned char composite[LIMIT]; /* 0 means not marked composite for odd numbers */

static bool isPrime(int x) {
    if (x < 2) return false;
    if ((x & 1) == 0) return x == 2;
    return composite[x] == 0;
}

static void buildSieve() {
    composite[0] = composite[1] = 1;
    for (int i = 3; 1LL * i * i < LIMIT; i += 2) {
        if (!composite[i]) {
            for (long long j = 1LL * i * i; j < LIMIT; j += 2LL * i) {
                composite[(int)j] = 1;
            }
        }
    }
}

static bool isLeap(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    buildSieve();

    /* February 29 is included here and checked separately for each year. */
    static const int monthDays[13] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    vector<pair<int, int> > monthDay;
    for (int m = 1; m <= 12; ++m) {
        for (int d = 1; d <= monthDays[m]; ++d) {
            if (isPrime(d) && isPrime(m * 100 + d)) {
                monthDay.push_back(make_pair(m, d));
            }
        }
    }

    /* Precompute every valid miracle date. */
    vector<int> dates;
    dates.reserve(60000);
    for (int y = 1; y <= 9999; ++y) {
        for (size_t k = 0; k < monthDay.size(); ++k) {
            int m = monthDay[k].first;
            int d = monthDay[k].second;
            if (m == 2 && d == 29 && !isLeap(y)) continue;

            int value = y * 10000 + m * 100 + d;
            if (isPrime(value)) {
                dates.push_back(value);
            }
        }
    }

    int T;
    cin >> T;
    while (T--) {
        string pat;
        cin >> pat;

        long long answer = 0;
        for (size_t i = 0; i < dates.size(); ++i) {
            int x = dates[i];
            bool ok = true;
            for (int pos = 7; pos >= 0; --pos) {
                int digit = x % 10;
                x /= 10;
                if (pat[pos] != '-' && pat[pos] - '0' != digit) {
                    ok = false;
                    break;
                }
            }
            if (ok) ++answer;
        }
        cout << answer << '\n';
    }

    return 0;
}
