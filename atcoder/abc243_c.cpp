#include <bits/stdc++.h>
using namespace std;

// Structure to store person info
struct Person {
    int x, y, idx;
    char dir;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<Person> people(N);
    for (int i = 0; i < N; ++i) {
        cin >> people[i].x >> people[i].y;
        people[i].idx = i;
    }
    string S;
    cin >> S;
    for (int i = 0; i < N; ++i) {
        people[i].dir = S[i];
    }

    // Map from y-coordinate to all people on that y
    map<int, vector<pair<int, char>>> y_map;
    for (int i = 0; i < N; ++i) {
        y_map[people[i].y].emplace_back(people[i].x, people[i].dir);
    }

    // For each y, check if there is a collision
    for (auto &kv : y_map) {
        auto &vec = kv.second;
        // Sort by x
        sort(vec.begin(), vec.end());
        // For each person from left to right, keep track of the rightmost R
        int min_L_x = INT_MAX;
        int max_R_x = -1;
        for (auto &p : vec) {
            int x = p.first;
            char d = p.second;
            if (d == 'R') {
                max_R_x = x;
            } else if (d == 'L') {
                // If there is an R to the left, collision possible
                if (max_R_x != -1 && max_R_x < x) {
                    cout << "Yes\n";
                    return 0;
                }
            }
        }
    }
    cout << "No\n";
    return 0;
}
