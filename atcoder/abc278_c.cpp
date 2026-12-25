#include <bits/stdc++.h>
// SNS follow/unfollow/mutual check simulation
// N can be up to 1e9, so we cannot store all users' followings
// Use unordered_map<int, unordered_set<int>> to store only active follow relations

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    // followings[a] = set of users that a follows
    unordered_map<int, unordered_set<int>> followings;

    vector<string> answers;

    for (int i = 0; i < Q; ++i) {
        int T, A, B;
        cin >> T >> A >> B;
        if (T == 1) {
            // A follows B
            followings[A].insert(B);
        } else if (T == 2) {
            // A unfollows B
            if (followings.count(A)) {
                followings[A].erase(B);
                // Optional: clean up empty sets to save memory
                if (followings[A].empty()) {
                    followings.erase(A);
                }
            }
        } else if (T == 3) {
            // Check if A follows B and B follows A
            bool ab = followings.count(A) && followings[A].count(B);
            bool ba = followings.count(B) && followings[B].count(A);
            if (ab && ba) {
                answers.push_back("Yes");
            } else {
                answers.push_back("No");
            }
        }
    }

    for (const string& ans : answers) {
        cout << ans << '\n';
    }

    return 0;
}
