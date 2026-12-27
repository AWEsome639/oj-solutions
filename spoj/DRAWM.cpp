#include <bits/stdc++.h>
using namespace std;

// Draw Mountains problem solution

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int C;
        cin >> C;
        if (C == -1) break;
        vector<int> H(C + 1);
        int maxH = 0;
        for (int i = 0; i <= C; ++i) {
            cin >> H[i];
            if (H[i] > maxH) maxH = H[i];
        }
        // grid: rows = maxH+1, cols = C
        vector<string> grid(maxH + 1, string(C, ' '));
        for (int i = 0; i < C; ++i) {
            int a = H[i], b = H[i + 1];
            char ch;
            if (a == b) ch = '_';
            else if (b == a + 1) ch = '/';
            else if (b == a - 1) ch = '\\';
            else ch = ' '; // should not happen
            int row = maxH - min(a, b);
            grid[row][i] = ch;
        }
        // print non-empty rows, left-aligned, trailing spaces stripped
        for (int r = 0; r <= maxH; ++r) {
            string &line = grid[r];
            int last = C - 1;
            while (last >= 0 && line[last] == ' ') --last;
            if (last >= 0) {
                cout << line.substr(0, last + 1) << '\n';
            }
        }
        cout << "***\n";
    }
    return 0;
}
