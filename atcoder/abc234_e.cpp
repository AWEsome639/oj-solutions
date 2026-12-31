#include <iostream>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    string xs;
    if (!(cin >> xs)) return 0;
    int n = (int)xs.size();
    unsigned long long X = 0;
    for (int i = 0; i < n; i++) X = X * 10 + (unsigned long long)(xs[i] - '0');
    string best = "";
    int maxLen = n + 2;
    if (maxLen < 2) maxLen = 2;
    for (int len = 1; len <= maxLen; len++) {
        for (int d0 = 1; d0 <= 9; d0++) {
            for (int diff = -9; diff <= 9; diff++) {
                string s;
                int d = d0;
                bool ok = true;
                for (int i = 0; i < len; i++) {
                    if (d < 0 || d > 9) { ok = false; break; }
                    s.push_back((char)('0' + d));
                    d += diff;
                }
                if (!ok) continue;
                if (len > (int)xs.size()) {
                    if (best.empty() || s.size() < best.size()) best = s;
                } else if (len == (int)xs.size()) {
                    if (s >= xs && (best.empty() || s < best)) best = s;
                }
            }
        }
        if (!best.empty()) break;
    }
    cout << best << "\n";
    return 0;
}
