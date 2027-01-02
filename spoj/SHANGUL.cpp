// SHANGUL - Simplified Hangul
// Recognize 7 simplified Hangul glyphs from a black-and-white bitmap.
// Glyphs (reference table):
//   a  : left vertical, middle horizontal arm to the right
//   o  : horizontal bar spanning left-right, vertical on one side
//   eo : right vertical, middle horizontal arm to the left
//   u  : top horizontal bar, vertical down from the middle (T)
//   i  : plain vertical stroke only
//   g  : top horizontal bar, vertical down at the right end
//   n  : bottom horizontal bar, vertical up at the left end
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

static string classify(const vector<string>& g, const vector<int>& cols,
                       const vector<int>& rows) {
    int r0 = rows.front(), r1 = rows.back();
    int c0 = cols.front(), c1 = cols.back();
    int H = r1 - r0 + 1, W = c1 - c0 + 1;
    vector<int> colCnt(W, 0), rowCnt(H, 0);
    for (int r : rows)
        for (int c : cols)
            if (g[r][c] == '#') { colCnt[c - c0]++; rowCnt[r - r0]++; }
    int vcol = 0;
    for (int i = 1; i < W; i++) if (colCnt[i] > colCnt[vcol]) vcol = i;
    int hrow = 0;
    for (int i = 1; i < H; i++) if (rowCnt[i] > rowCnt[hrow]) hrow = i;
    // No horizontal bar: plain vertical stroke.
    if (rowCnt[hrow] <= 1) return "i";
    int hcL = c1, hcR = c0;
    for (int c : cols) if (g[r0 + hrow][c] == '#') { hcL = min(hcL, c); hcR = max(hcR, c); }
    int vAbs = c0 + vcol;
    const char* rel = (vAbs <= hcL) ? "L" : (vAbs >= hcR) ? "R" : "C";
    // vertical stroke length above / below the horizontal bar
    int up = 0, down = 0;
    for (int r : rows) {
        if (g[r][vAbs] != '#') continue;
        if (r < r0 + hrow) up++;
        else if (r > r0 + hrow) down++;
    }
    bool through = up > 0 && down > 0;   // vertical crosses the bar
    bool above = up > 0 && down == 0;    // vertical only above the bar
    if (through) {
        if (rel[0] == 'L') return "a";   // left vertical, arm right
        return "eo";                     // right vertical, arm left
    }
    if (above) {
        if (rel[0] == 'L') return "n";   // left vertical, bottom bar right
        return "o";                      // bar spans, vertical above
    }
    // vertical only below the bar
    if (rel[0] == 'R') return "g";        // top bar, right vertical down
    return "u";                          // top bar, vertical down from middle
}

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2) {
        if (n == 0 && m == 0) break;
        vector<string> g(n);
        for (int i = 0; i < n; i++) {
            char buf[560];
            scanf("%s", buf);
            g[i] = string(buf);
        }
        // non-empty columns grouped into clusters
        vector<int> colActive(m, 0);
        for (int c = 0; c < m; c++)
            for (int r = 0; r < n; r++)
                if (g[r][c] == '#') { colActive[c] = 1; break; }
        vector<vector<int>> clusters;
        for (int c = 0; c < m; c++) {
            if (!colActive[c]) continue;
            if (!clusters.empty() && c == clusters.back().back() + 1)
                clusters.back().push_back(c);
            else
                clusters.push_back(vector<int>{c});
        }
        string out;
        for (const auto& cols : clusters) {
            vector<int> rowActive(n, 0);
            for (int r = 0; r < n; r++)
                for (int c : cols)
                    if (g[r][c] == '#') { rowActive[r] = 1; break; }
            vector<vector<int>> segs;
            for (int r = 0; r < n; r++) {
                if (!rowActive[r]) continue;
                if (!segs.empty() && r == segs.back().back() + 1)
                    segs.back().push_back(r);
                else
                    segs.push_back(vector<int>{r});
            }
            for (const auto& rows : segs)
                out += classify(g, cols, rows);
        }
        printf("%s\n", out.c_str());
    }
    return 0;
}
