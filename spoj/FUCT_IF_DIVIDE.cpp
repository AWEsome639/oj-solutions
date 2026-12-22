#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long m, n;
        cin >> m >> n;
        if (n == 0) {
            cout << "denominator cannot be zero" << endl;
            continue;
        }
        double ans = (double)m / n;
        ostringstream oss;
        oss << fixed << setprecision(6) << ans;
        string s = oss.str();
        // Trim trailing zeros and possible dot
        size_t dot = s.find('.');
        if (dot != string::npos) {
            // Remove trailing zeros
            size_t last_nonzero = s.find_last_not_of('0');
            if (last_nonzero != string::npos && last_nonzero >= dot) {
                s.erase(last_nonzero + 1);
            }
            // Remove dot if it's at the end
            if (s.back() == '.') s.pop_back();
        }
        cout << s << endl;
    }
    return 0;
}