#include <bits/stdc++.h>
using namespace std;

// Directions: right, down-right, down, down-left, left, up-left, up, up-right
const int dx[8] = {0, 1, 1, 1, 0, -1, -1, -1};
const int dy[8] = {1, 1, 0, -1, -1, -1, 0, 1};

int main() {
    int N;
    cin >> N;
    vector<string> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    string ans = "0";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            for (int d = 0; d < 8; ++d) {
                int x = i, y = j;
                string s;
                for (int k = 0; k < N; ++k) {
                    s += A[x][y];
                    x = (x + dx[d] + N) % N;
                    y = (y + dy[d] + N) % N;
                }
                if (s > ans) ans = s;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
