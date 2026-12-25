#include <bits/stdc++.h>
using namespace std;

// For each UTC hour t (0..23), compute how many employees can attend
// if the meeting is held from t to t+1 (mod 24).
// For each base, their local time at UTC t is (t + X_i) % 24.
// The meeting is within 9:00-18:00 local if 9 <= local_time < 18.

int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> bases(N);
    for (int i = 0; i < N; ++i) {
        cin >> bases[i].first >> bases[i].second; // W_i, X_i
    }

    // For each UTC hour t, total employees who can attend
    vector<int> attend(24, 0);

    for (int t = 0; t < 24; ++t) {
        int total = 0;
        for (int i = 0; i < N; ++i) {
            int W = bases[i].first;
            int X = bases[i].second;
            int local_time = (t + X) % 24;
            if (9 <= local_time && local_time < 18) {
                total += W;
            }
        }
        attend[t] = total;
    }

    int ans = *max_element(attend.begin(), attend.end());
    cout << ans << endl;
    return 0;
}
