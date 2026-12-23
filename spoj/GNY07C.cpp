#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (!(cin >> N)) return 0;
    string line;
    getline(cin, line); // consume the rest of the first line

    for (int tc = 1; tc <= N; ++tc) {
        int R, C;
        cin >> R >> C;
        getline(cin, line); // the text may contain spaces

        // drop the single separator space and any trailing whitespace
        size_t p = 0;
        while (p < line.size() && line[p] == ' ') ++p;
        line = line.substr(p);
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' '))
            line.pop_back();

        // build the bit stream, MSB first, 5 bits per character
        vector<int> bits;
        bits.reserve(line.size() * 5);
        for (char ch : line) {
            int v = (ch == ' ') ? 0 : (ch - 'A' + 1);
            for (int b = 4; b >= 0; --b) bits.push_back((v >> b) & 1);
        }

        vector<vector<int>> mat(R, vector<int>(C, 0));

        // fill in a clockwise spiral starting at the top-left corner
        int top = 0, bot = R - 1, left = 0, right = C - 1;
        size_t idx = 0;
        while (top <= bot && left <= right) {
            for (int j = left; j <= right; ++j)
                mat[top][j] = (idx < bits.size()) ? bits[idx++] : 0;
            ++top;

            for (int i = top; i <= bot; ++i)
                mat[i][right] = (idx < bits.size()) ? bits[idx++] : 0;
            --right;

            if (top <= bot) {
                for (int j = right; j >= left; --j)
                    mat[bot][j] = (idx < bits.size()) ? bits[idx++] : 0;
                --bot;
            }

            if (left <= right) {
                for (int i = bot; i >= top; --i)
                    mat[i][left] = (idx < bits.size()) ? bits[idx++] : 0;
                ++left;
            }
        }

        string out;
        out.reserve(R * C);
        for (int i = 0; i < R; ++i)
            for (int j = 0; j < C; ++j)
                out += char('0' + mat[i][j]);

        cout << tc << ' ' << out << '\n';
    }
    return 0;
}
