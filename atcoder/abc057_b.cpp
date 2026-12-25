#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<pair<int, int>> students(N);
    vector<pair<int, int>> checkpoints(M);

    // Read students' coordinates
    for (int i = 0; i < N; ++i) {
        cin >> students[i].first >> students[i].second;
    }
    // Read checkpoints' coordinates
    for (int j = 0; j < M; ++j) {
        cin >> checkpoints[j].first >> checkpoints[j].second;
    }

    // For each student, find the nearest checkpoint
    for (int i = 0; i < N; ++i) {
        int min_dist = INT_MAX;
        int min_idx = -1;
        for (int j = 0; j < M; ++j) {
            int dist = abs(students[i].first - checkpoints[j].first) +
                       abs(students[i].second - checkpoints[j].second);
            if (dist < min_dist) {
                min_dist = dist;
                min_idx = j;
            }
        }
        // Output 1-based index
        cout << (min_idx + 1) << endl;
    }
    return 0;
}
