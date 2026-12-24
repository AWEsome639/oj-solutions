#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> ab(N);
    for (int i = 0; i < N; ++i) {
        cin >> ab[i].first >> ab[i].second;
    }

    // Case 1: Assign both works to the same employee
    int min_sum = INT_MAX;
    for (int i = 0; i < N; ++i) {
        min_sum = min(min_sum, ab[i].first + ab[i].second);
    }

    // Case 2: Assign works to different employees
    int min_time = INT_MAX;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            int t = max(ab[i].first, ab[j].second);
            min_time = min(min_time, t);
        }
    }

    // Output the minimal time
    cout << min(min_sum, min_time) << endl;
    return 0;
}
