#include <bits/stdc++.h>
using namespace std;

// Directions: 0 = east, 1 = south, 2 = west, 3 = north
// dx, dy arrays represent movement in each direction
int main() {
    int N;
    string T;
    cin >> N >> T;

    int x = 0, y = 0;
    int dir = 0; // 0: east, 1: south, 2: west, 3: north
    int dx[4] = {1, 0, -1, 0};
    int dy[4] = {0, -1, 0, 1};

    for (char c : T) {
        if (c == 'S') {
            x += dx[dir];
            y += dy[dir];
        } else if (c == 'R') {
            dir = (dir + 1) % 4;
        }
    }

    cout << x << " " << y << endl;
    return 0;
}
