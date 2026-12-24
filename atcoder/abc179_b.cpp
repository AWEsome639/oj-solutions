#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> dice(N);
    for (int i = 0; i < N; ++i) {
        cin >> dice[i].first >> dice[i].second;
    }
    // Check for three consecutive doublets
    for (int i = 0; i <= N - 3; ++i) {
        if (dice[i].first == dice[i].second &&
            dice[i+1].first == dice[i+1].second &&
            dice[i+2].first == dice[i+2].second) {
            cout << "Yes" << endl;
            return 0;
        }
    }
    cout << "No" << endl;
    return 0;
}
