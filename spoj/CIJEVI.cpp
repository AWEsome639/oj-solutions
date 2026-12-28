#include <bits/stdc++.h>
using namespace std;
static const int DU = 1, DD = 2, DL = 4, DR = 8;
static int portMask(char ch) {
    if (ch == '-') return DL | DR;
    if (ch == '|') return DU | DD;
    if (ch == '+') return DU | DD | DL | DR;
    if (ch == '1') return DR | DD;
    if (ch == '2') return DU | DR;
    if (ch == '3') return DU | DL;
    if (ch == '4') return DD | DL;
    return 0;
}
static int opp(int bit) {
    if (bit == DU) return DD;
    if (bit == DD) return DU;
    if (bit == DL) return DR;
    return DL;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    vector<string> g(R);
    for (int i = 0; i < R; i++) cin >> g[i];
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    const int bits[4] = {DU, DD, DL, DR};
    int mr = -1, mc = -1, zr = -1, zc = -1;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        if (g[i][j] == 'M') { mr = i; mc = j; }
        if (g[i][j] == 'Z') { zr = i; zc = j; }
    }
    auto isBlock = [&](int r, int c) -> bool {
        if (r < 0 || r >= R || c < 0 || c >= C) return false;
        char ch = g[r][c];
        return ch != '.' && ch != 'M' && ch != 'Z';
    };
    auto verify = [&]() -> bool {
        // find unique neighbor block of M
        int sr = -1, sc = -1, smd = -1;
        int cntM = 0;
        for (int d = 0; d < 4; d++) {
            int nr = mr + dr[d], nc = mc + dc[d];
            if (isBlock(nr, nc)) { cntM++; sr = nr; sc = nc; smd = d; }
        }
        if (cntM != 1) return false;
        int cntZ = 0;
        for (int d = 0; d < 4; d++) {
            int nr = zr + dr[d], nc = zc + dc[d];
            if (isBlock(nr, nc)) cntZ++;
        }
        if (cntZ != 1) return false;
        vector<vector<int>> used(R, vector<int>(C, 0));
        int cr = sr, cc = sc;
        int md = smd; // movement direction from previous to current; bit = bits[md]
        int steps = 0;
        while (true) {
            if (++steps > 4 * R * C + 10) return false;
            int pm = portMask(g[cr][cc]);
            int entryPort = opp(bits[md]);
            if (!(pm & entryPort)) return false;
            if (used[cr][cc] & entryPort) return false;
            used[cr][cc] |= entryPort;
            int exitPort;
            if (g[cr][cc] == '+') exitPort = opp(entryPort);
            else exitPort = pm ^ entryPort;
            if (!(pm & exitPort)) return false;
            if (used[cr][cc] & exitPort) return false;
            used[cr][cc] |= exitPort;
            int nd = -1;
            for (int d = 0; d < 4; d++) if (bits[d] == exitPort) { nd = d; break; }
            int nr = cr + dr[nd], nc = cc + dc[nd];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) return false;
            if (g[nr][nc] == 'Z') break;
            if (!isBlock(nr, nc)) return false;
            cr = nr; cc = nc; md = nd;
        }
        // verify all blocks fully used
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            if (isBlock(i, j)) {
                int pm = portMask(g[i][j]);
                if (used[i][j] != pm) return false;
            }
        }
        return true;
    };
    auto maskToType = [&](int mask) -> char {
        if (mask == (DL | DR)) return '-';
        if (mask == (DU | DD)) return '|';
        if (mask == (DU | DD | DL | DR)) return '+';
        if (mask == (DR | DD)) return '1';
        if (mask == (DU | DR)) return '2';
        if (mask == (DU | DL)) return '3';
        if (mask == (DD | DL)) return '4';
        return 0;
    };
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (g[r][c] != '.') continue;
            int need = 0;
            bool ok = true;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                char nch = g[nr][nc];
                if (isBlock(nr, nc)) {
                    if (portMask(nch) & opp(bits[d])) need |= bits[d];
                } else if (nch == 'M' || nch == 'Z') {
                    // if this endpoint has no other adjacent block, candidate must connect to it
                    int cnt = 0;
                    for (int e = 0; e < 4; e++) {
                        int xr = nr + dr[e], xc = nc + dc[e];
                        if (xr == r && xc == c) continue;
                        if (isBlock(xr, xc)) cnt++;
                    }
                    if (cnt == 0) need |= bits[d];
                }
            }
            char type = maskToType(need);
            if (!type) continue;
            g[r][c] = type;
            bool good = verify();
            g[r][c] = '.';
            if (good) {
                cout << (r + 1) << ' ' << (c + 1) << ' ' << type << '\n';
                return 0;
            }
        }
    }
    return 0;
}
