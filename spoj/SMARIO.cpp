#include <bits/stdc++.h>
using namespace std;
int main() {
    int R, C, W;
    string output;
    while (scanf("%d %d %d", &R, &C, &W) == 3) {
        if (R == 0 && C == 0 && W == 0) break;
        vector<string> cell((size_t)W * R);
        for (int w = 0; w < W; ++w)
            for (int r = 0; r < R; ++r) {
                char buf[32];
                scanf("%s", buf);
                cell[(size_t)w * R + r] = buf;
            }
        int P = W * R * C;
        vector<int> coinBit(P, 0);
        int K = 0, start = -1;
        vector<char> isGoal(P, 0);
        for (int w = 0; w < W; ++w)
            for (int r = 0; r < R; ++r)
                for (int c = 0; c < C; ++c) {
                    int p = (w * R + r) * C + c;
                    char ch = cell[(size_t)w * R + r][c];
                    if (ch == 'C') coinBit[p] = 1 << (K++);
                    else if (ch == 'S') start = p;
                    else if (ch == 'M') isGoal[p] = 1;
                }
        // resolve target when moving into cell (w,r,c); returns stable pos or -1
        auto resolve = [&](int w, int r, int c) -> int {
            char ch = cell[(size_t)w * R + r][c];
            if (ch == '#') return -1;
            int guard = 0;
            while (ch == 'D' || ch == 'U') {
                if (++guard > 2 * W + 3) return -1;
                if (ch == 'D') {
                    if (w + 1 >= W) return -1;
                    ++w;
                } else {
                    if (w - 1 < 0) return -1;
                    --w;
                }
                ch = cell[(size_t)w * R + r][c];
                if (ch == '#') return -1;
            }
            return (w * R + r) * C + c;
        };
        vector<array<int, 4>> dest(P);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int w = 0; w < W; ++w)
            for (int r = 0; r < R; ++r)
                for (int c = 0; c < C; ++c) {
                    int p = (w * R + r) * C + c;
                    dest[p].fill(-1);
                    char cur = cell[(size_t)w * R + r][c];
                    if (cur == '#' || cur == 'D' || cur == 'U') continue;
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                        dest[p][d] = resolve(w, nr, nc);
                    }
                }
        int MASK = 1 << K;
        size_t total = (size_t)P * MASK;
        vector<int> dist(total, -1);
        vector<int> q(total);
        int head = 0, tail = 0;
        int goalMask = MASK - 1;
        int ans = -1;
        if (start >= 0) {
            int st = start * MASK;
            dist[st] = 0;
            q[tail++] = st;
        }
        while (head < tail) {
            int state = q[head++];
            int mask = state & (MASK - 1);
            int p = state >> K;
            if (isGoal[p] && mask == goalMask) { ans = dist[state]; break; }
            int nd = dist[state] + 1;
            for (int d = 0; d < 4; ++d) {
                int np = dest[p][d];
                if (np < 0) continue;
                if (isGoal[np] && mask != goalMask) continue;
                int nmask = mask | coinBit[np];
                int ns = np * MASK + nmask;  // p*MASK = p<<K
                if (dist[ns] == -1) {
                    dist[ns] = nd;
                    q[tail++] = ns;
                }
            }
        }
        if (ans < 0) output += "Mario failed to save princess\n";
        else output += "Mario saved the princess in " + to_string(ans) + " steps\n";
    }
    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
