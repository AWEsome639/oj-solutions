#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> G;
    G.push_back("H-H");
    for (int step = 2; step <= N; ++step) {
        int h = (int)G.size(), w = (int)G[0].size();
        int Hh = 2 * h + 1, Ww = 2 * w + 1;
        vector<string> M(Hh, string(Ww, ' '));
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) {
                char ch = G[i][j];
                M[i][j] = ch;
                M[i][j + w + 1] = ch;
                M[i + h + 1][j] = ch;
                M[i + h + 1][j + w + 1] = ch;
            }
        int sep = h;
        int c1 = w / 2, c2 = w + 1 + w / 2;
        for (int c : {c1, c2}) {
            M[sep][c] = '|';
            int r = sep - 1;
            while (r >= 0 && M[r][c] == ' ') { M[r][c] = '|'; --r; }
            r = sep + 1;
            while (r < Hh && M[r][c] == ' ') { M[r][c] = '|'; ++r; }
        }
        for (int c = c1 + 1; c < c2; ++c) M[sep][c] = '-';
        G.swap(M);
    }
    string out;
    for (string &row : G) {
        int last = (int)row.size() - 1;
        while (last >= 0 && row[last] == ' ') --last;
        out.append(row, 0, last + 1);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
