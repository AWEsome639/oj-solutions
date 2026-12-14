#include <bits/stdc++.h>
using namespace std;

long long solve(long long a, long long b) {
    long long crs_below = b, crs_above = a;
    long long ans = 0;
    bool on_y_axis = true;
    while (true) {
        if (crs_below > crs_above) {
            long long mul = (crs_below - 1) / crs_above;
            ans += mul * (on_y_axis ? 1 : 2);
            crs_below -= mul * crs_above;
        } else {
            long long mul = crs_above / crs_below;
            ans += mul;
            crs_above -= mul * crs_below;
            on_y_axis = false;
            if (crs_above == 0) break;
        }
    }
    return ans + 2 * (crs_below - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long long a, b;
        cin >> a >> b;
        cout << solve(a, b) << "\n";
    }
    return 0;
}
// Time: O(T log(a+b)), Memory: O(1)
