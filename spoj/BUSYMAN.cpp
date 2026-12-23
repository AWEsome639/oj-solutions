#include <bits/stdc++.h>
using namespace std;

// Function to calculate the maximum number of activities
int maxActivities(vector<pair<int, int>> &activities) {
    // Sort activities by their end time
    sort(activities.begin(), activities.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        return a.second < b.second;
    });

    int count = 0;
    int last_end_time = -1;

    // Iterate through the activities
    for (const auto &activity : activities) {
        if (activity.first >= last_end_time) {
            count++;
            last_end_time = activity.second;
        }
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<pair<int, int>> activities(N);
        for (int i = 0; i < N; ++i) {
            cin >> activities[i].first >> activities[i].second;
        }

        cout << maxActivities(activities) << '\n';
    }

    return 0;
}
