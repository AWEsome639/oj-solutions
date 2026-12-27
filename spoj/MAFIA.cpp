#include <bits/stdc++.h>
using namespace std;

// Greedy interval stabbing: sort by right endpoint, pick b if not covered
int main() {
    int N;
    cin >> N;
    vector<pair<long long, long long>> intervals(N);
    for (int i = 0; i < N; ++i) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    // Sort by right endpoint
    sort(intervals.begin(), intervals.end(), [](const pair<long long, long long>& x, const pair<long long, long long>& y) {
        return x.second < y.second;
    });
    long long last = LLONG_MIN;
    int count = 0;
    for (int i = 0; i < N; ++i) {
        long long a = intervals[i].first, b = intervals[i].second;
        if (last < a) {
            // Not covered, pick b
            ++count;
            last = b;
        }
    }
    cout << count << endl;
    return 0;
}
