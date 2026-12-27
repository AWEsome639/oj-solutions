#include <bits/stdc++.h>
// ASCII only comments
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    char c;
    // Direction map: N=(0,-1), S=(0,1), E=(1,0), W=(-1,0)
    map<char, pair<int, int>> dir = {
        {'N', {0, -1}},
        {'S', {0, 1}},
        {'E', {1, 0}},
        {'W', {-1, 0}}
    };

    while (cin >> c) {
        if (c == 'P') {
            // Reset for new test case
            long long x = 0, y = 0;
            long long px = 0, py = 0;
            long long area2 = 0;
            long long steps = 0;
            while (cin >> c) {
                if (c == 'K') {
                    // Output answer: |area2|/2 + steps/2 + 1
                    cout << (llabs(area2) / 2 + steps / 2 + 1) << '\n';
                    break;
                }
                if (dir.count(c)) {
                    // Move in direction
                    x += dir[c].first;
                    y += dir[c].second;
                    area2 += px * y - x * py;
                    px = x;
                    py = y;
                    steps++;
                }
                // Ignore any other chars (shouldn't happen)
            }
        }
        // Ignore any other chars outside test cases
    }
    return 0;
}
