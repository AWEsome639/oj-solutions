#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    // All of Bob's direct friends.
    set<int> friends;
    vector<vector<int>> lists(n);

    for (int i = 0; i < n; ++i) {
        int id, m;
        cin >> id >> m;           // friend's ID and size of his friend list
        friends.insert(id);       // record a direct friend of Bob
        lists[i].resize(m);
        for (int j = 0; j < m; ++j) {
            cin >> lists[i][j];   // one entry of that friend's friend list
        }
    }

    // Collect IDs that are a friend of some direct friend but not a direct friend.
    set<int> fof;
    for (int i = 0; i < n; ++i) {
        for (int y : lists[i]) {
            if (friends.find(y) == friends.end()) {
                fof.insert(y);    // deduplicate automatically
            }
        }
    }

    cout << fof.size() << "\n";
    return 0;
}
