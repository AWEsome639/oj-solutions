#include <bits/stdc++.h>
// PRINTMOVE - Matrix shift commands
// Input: N M, Q, Q commands (up/down/left/right)
// Output: initial matrix, then after each command, print matrix after shift

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    int total = N * M;
    int width = to_string(total).size();

    // Build initial matrix
    vector<vector<int>> mat(N, vector<int>(M));
    int val = 1;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            mat[i][j] = val++;

    // Print initial matrix
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (j) cout << ' ';
            cout << setw(width) << setfill('0') << mat[i][j];
        }
        cout << '\n';
    }

    int Q;
    cin >> Q;
    string cmd;
    for (int k = 1; k <= Q; ++k) {
        cin >> cmd;
        if (cmd == "up") {
            // Shift rows up: row 0 to bottom
            vector<vector<int>> tmp(N, vector<int>(M));
            for (int i = 0; i < N; ++i)
                tmp[i] = mat[(i + 1) % N];
            mat = tmp;
        } else if (cmd == "down") {
            // Shift rows down: bottom row to top
            vector<vector<int>> tmp(N, vector<int>(M));
            for (int i = 0; i < N; ++i)
                tmp[i] = mat[(i - 1 + N) % N];
            mat = tmp;
        } else if (cmd == "left") {
            // Shift columns left: col 0 to last
            vector<vector<int>> tmp(N, vector<int>(M));
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < M; ++j)
                    tmp[i][j] = mat[i][(j + 1) % M];
            mat = tmp;
        } else if (cmd == "right") {
            // Shift columns right: last col to col 0
            vector<vector<int>> tmp(N, vector<int>(M));
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < M; ++j)
                    tmp[i][j] = mat[i][(j - 1 + M) % M];
            mat = tmp;
        }
        cout << "Command #" << k << ":\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                if (j) cout << ' ';
                cout << setw(width) << setfill('0') << mat[i][j];
            }
            cout << '\n';
        }
    }
    return 0;
}
