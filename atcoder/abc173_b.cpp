#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Counters for each verdict
    int ac = 0, wa = 0, tle = 0, re = 0;

    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        if (s == "AC") {
            ++ac;
        } else if (s == "WA") {
            ++wa;
        } else if (s == "TLE") {
            ++tle;
        } else if (s == "RE") {
            ++re;
        }
        // No other verdicts possible as per constraints
    }

    // Output in required format
    cout << "AC x " << ac << '\n';
    cout << "WA x " << wa << '\n';
    cout << "TLE x " << tle << '\n';
    cout << "RE x " << re << '\n';

    return 0;
}
