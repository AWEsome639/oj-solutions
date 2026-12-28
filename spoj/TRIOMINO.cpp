#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    static int triomino[1005][2][2];
    memset(triomino, 0, sizeof(triomino));
    int dx[] = {0, 0, 1, 1};
    int dy[] = {0, 1, 0, 1};
    for (int i = 1; i <= 800; i++) {
        for (int j = 0; j < 4; j++) {
            vector<char> seen(128, 0);
            if (dx[j] == 0) seen[triomino[i - 1][1][dy[j]]] = 1;
            if (dy[j] == 0) seen[triomino[i - 1][dx[j]][1]] = 1;
            for (int k = 0; k + 2 <= i; k++) {
                int a = triomino[k][dx[j]][1] ^ triomino[i - k - 2][0][dy[j]];
                int b = triomino[k][dx[j]][0] ^ triomino[i - k - 2][1][dy[j]];
                if (a < (int)seen.size()) seen[a] = 1;
                if (b < (int)seen.size()) seen[b] = 1;
            }
            int g = 0;
            while (g < (int)seen.size() && seen[g]) g++;
            triomino[i][dx[j]][dy[j]] = g;
        }
    }
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        if (N >= 1 && N <= 800) cout << (triomino[N][1][1] ? "X" : "Y") << '\n';
        else cout << (N % 3 == 1 ? "Y" : "X") << '\n';
    }
    return 0;
}
