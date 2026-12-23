#include <bits/stdc++.h>
using namespace std;
int main() {
    int R, C;
    if (scanf("%d %d", &R, &C) != 2) return 0;
    vector<string> g(R);
    for (int i = 0; i < R; ++i) {
        char buf[64];
        scanf("%s", buf);
        g[i] = buf;
    }
    int start = -1, K = 0;
    vector<int> stoneBit(R * C, 0);
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            if (g[r][c] == 'S') start = r * C + c;
            else if (g[r][c] == '*') stoneBit[r * C + c] = 1 << (K++);
        }
    int cells = R * C;
    vector<array<int,4>> stopPos(cells), coverMask(cells);
    const int dr[4] = {1, 0, 0, -1};
    const int dc[4] = {0, -1, 1, 0};
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            int p = r * C + c;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C || g[nr][nc] == '#') {
                    stopPos[p][d] = p; coverMask[p][d] = 0;
                    continue;
                }
                int cr = nr, cc = nc, mask = 0;
                while (true) {
                    int cp = cr * C + cc;
                    mask |= stoneBit[cp];
                    int tr = cr + dr[d], tc = cc + dc[d];
                    if (tr < 0 || tr >= R || tc < 0 || tc >= C || g[tr][tc] == '#') break;
                    cr = tr; cc = tc;
                }
                stopPos[p][d] = cr * C + cc;
                coverMask[p][d] = mask;
            }
        }
    int FULL = (1 << K) - 1;
    int M = 1 << K;
    size_t total = (size_t)cells * M;
    vector<int> parent(total, -1);
    vector<signed char> pdir(total, -1);
    vector<int> q(total);
    int head = 0, tail = 0;
    int st = start * M;
    parent[st] = -2;
    q[tail++] = st;
    int goal = -1;
    if (FULL == 0) goal = st;
    while (head < tail && goal < 0) {
        int cur = q[head++];
        int mask = cur & FULL;
        int pos = cur >> K;
        for (int d = 0; d < 4; ++d) {
            int np = stopPos[pos][d];
            if (np == pos) continue;
            int nmask = mask | coverMask[pos][d];
            int ns = np * M + nmask;
            if (parent[ns] != -1) continue;
            parent[ns] = cur;
            pdir[ns] = (signed char)d;
            if (nmask == FULL) { goal = ns; break; }
            q[tail++] = ns;
        }
    }
    const char* names[4] = {"Down", "Left", "Right", "Up"};
    vector<int> path;
    if (goal < 0) { printf("0\n\n"); return 0; }
    for (int v = goal; v != -2; v = parent[v]) {
        if (parent[v] == -2) break;
        path.push_back(pdir[v]);
    }
    reverse(path.begin(), path.end());
    string out;
    out += to_string(path.size());
    out.push_back('\n');
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) out.push_back('-');
        out += names[path[i]];
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
