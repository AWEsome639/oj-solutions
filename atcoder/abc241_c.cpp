#include <bits/stdc++.h>
using namespace std;

// Directions: right, down, down-right, down-left
const int dx[4] = {0, 1, 1, 1};
const int dy[4] = {1, 0, 1, -1};

// Check if in bounds
inline bool in_grid(int x, int y, int N) {
    return x >= 0 && x < N && y >= 0 && y < N;
}

// Check if there is a line of 6 with at most 2 whites in a given direction
bool check(const vector<string>& grid, int N) {
    for (int dir = 0; dir < 4; ++dir) {
        int len = 6;
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                int cnt_black = 0, cnt_white = 0;
                bool ok = true;
                for (int k = 0; k < len; ++k) {
                    int ni = i + dx[dir] * k;
                    int nj = j + dy[dir] * k;
                    if (!in_grid(ni, nj, N)) {
                        ok = false;
                        break;
                    }
                    if (grid[ni][nj] == '#') cnt_black++;
                    else if (grid[ni][nj] == '.') cnt_white++;
                }
                if (ok && cnt_white <= 2) return true;
            }
        }
    }
    return false;
}

int main() {
    int N;
    cin >> N;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    if (check(S, N)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
