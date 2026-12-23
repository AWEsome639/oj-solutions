#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const char* haabMonths[19] = {
        "pop", "no", "zip", "zotz", "tzec", "xul", "yoxkin", "mol", "chen",
        "yax", "zac", "ceh", "mac", "kankin", "muan", "pax", "koyab", "cumhu",
        "uayet"
    };
    const char* tzolkinNames[20] = {
        "imix", "ik", "akbal", "kan", "chicchan", "cimi", "manik", "lamat",
        "muluk", "ok", "chuen", "eb", "ben", "ix", "mem", "cib", "caban",
        "eznab", "canac", "ahau"
    };

    int n;
    if (!(cin >> n)) return 0;

    vector<string> out;
    out.reserve(n);

    for (int i = 0; i < n; ++i) {
        string dayToken, month;
        long long year;
        cin >> dayToken >> month >> year;

        // the day field arrives as "dd." so drop the trailing dot
        if (!dayToken.empty() && dayToken.back() == '.') dayToken.pop_back();
        int day = stoi(dayToken);

        int monthIndex = 0;
        for (int m = 0; m < 19; ++m) {
            if (month == haabMonths[m]) {
                monthIndex = m;
                break;
            }
        }

        // total days elapsed since the beginning of the world
        long long total = year * 365LL + (long long)monthIndex * 20LL + day;

        long long tzolkinYear = total / 260;
        long long rest = total % 260;

        int number = (int)(rest % 13) + 1;
        const char* name = tzolkinNames[rest % 20];

        out.push_back(to_string(number) + " " + name + " " + to_string(tzolkinYear));
    }

    cout << out.size() << "\n";
    for (const string& s : out) cout << s << "\n";

    return 0;
}
