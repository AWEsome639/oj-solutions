#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    long long K;
    cin >> N >> K;

    // Store friends as (A_i, B_i)
    vector<pair<long long, long long>> friends(N);
    for (int i = 0; i < N; ++i) {
        cin >> friends[i].first >> friends[i].second;
    }

    // Sort friends by village number
    sort(friends.begin(), friends.end());

    // Merge friends at the same village
    vector<pair<long long, long long>> merged;
    for (int i = 0; i < N; ++i) {
        if (!merged.empty() && merged.back().first == friends[i].first) {
            merged.back().second += friends[i].second;
        } else {
            merged.push_back(friends[i]);
        }
    }

    // Current position and money
    long long pos = 0;
    long long money = K;

    // Traverse friends
    for (size_t i = 0; i < merged.size(); ++i) {
        long long next_village = merged[i].first;
        long long dist = next_village - pos;
        if (money < dist) {
            // Can't reach next friend
            pos += money;
            cout << pos << '\n';
            return 0;
        }
        // Move to friend's village
        money -= dist;
        pos = next_village;
        // Get money from friend
        money += merged[i].second;
    }

    // After all friends, move as far as possible
    pos += money;
    cout << pos << '\n';
    return 0;
}
