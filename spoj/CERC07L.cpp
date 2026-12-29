#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p;
    DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) p[a] = b; }
};
static bool isWire(char c) {
    return c == '-' || c == '|' || c == '+' || c == '=' || c == 'o' || c == 'x';
}
static bool accepts(char c, int dir) { // 0 up,1 down,2 left,3 right
    if (c == '+') return true;
    if (c == '-') return dir == 2 || dir == 3;
    if (c == '|') return dir == 0 || dir == 1;
    if (c == '=' || c == 'o') return dir == 2 || dir == 3;
    if (c == 'x') return true;
    return false;
}
struct Gate {
    int minr, maxr, minc, maxc;
    char type; // '1','&','='
    vector<int> inComps;
    vector<pair<int,int> > outPorts; // (comp,negated) maybe store neg separately
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    vector<string> lines;
    string cur;
    while (getline(cin, cur)) {
        if (!cur.empty() && cur.back() == '\r') cur.pop_back();
        lines.push_back(cur);
    }
    size_t li = 0;
    bool prevStar = false;
    vector<string> pic;
    auto process = [&](vector<string> &g) {
        int R = (int)g.size();
        int C = 0;
        for (auto &s : g) C = max(C, (int)s.size());
        if (C == 0) C = 1;
        for (auto &s : g) if ((int)s.size() < C) s.resize(C, ' ');
        auto inside = [&](int r, int c) { return r >= 0 && r < R && c >= 0 && c < C; };
        int N = R * C;
        DSU dsu(2 * N);
        auto id = [&](int r, int c) { return r * C + c; };
        auto nodeH = [&](int r, int c) { return 2 * id(r, c); };
        auto nodeV = [&](int r, int c) { return 2 * id(r, c) + 1; };
        // Build connectivity of wire cells. Each 'x' has independent horizontal (H) and vertical (V) conduits.
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                char a = g[r][c];
                if (!isWire(a)) continue;
                // horizontal connection with right neighbor
                if (c + 1 < C) {
                    char b = g[r][c + 1];
                    if (isWire(b)) {
                        bool okA = (a == 'x') ? true : accepts(a, 3);
                        bool okB = (b == 'x') ? true : accepts(b, 2);
                        if (okA && okB) {
                            int na = (a == 'x') ? nodeH(r, c) : nodeH(r, c);
                            int nb = (b == 'x') ? nodeH(r, c + 1) : nodeH(r, c + 1);
                            dsu.unite(na, nb);
                        }
                    }
                }
                // vertical connection with down neighbor
                if (r + 1 < R) {
                    char b = g[r + 1][c];
                    if (isWire(b)) {
                        bool okA = (a == 'x') ? true : accepts(a, 1);
                        bool okB = (b == 'x') ? true : accepts(b, 0);
                        if (okA && okB) {
                            int na = (a == 'x') ? nodeV(r, c) : nodeH(r, c);
                            int nb = (b == 'x') ? nodeV(r + 1, c) : nodeH(r + 1, c);
                            dsu.unite(na, nb);
                        }
                    }
                }
            }
        }
        // Find gates: connected components of '#'
        vector<vector<char> > vis(R, vector<char>(C, 0));
        vector<Gate> gates;
        int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == '#' && !vis[r][c]) {
                queue<pair<int,int> > q;
                q.push(make_pair(r, c));
                vis[r][c] = 1;
                int minr = r, maxr = r, minc = c, maxc = c;
                while (!q.empty()) {
                    auto pr = q.front(); q.pop();
                    int x = pr.first, y = pr.second;
                    minr = min(minr, x); maxr = max(maxr, x);
                    minc = min(minc, y); maxc = max(maxc, y);
                    for (int k = 0; k < 4; k++) {
                        int nx = x + dr[k], ny = y + dc[k];
                        if (inside(nx, ny) && g[nx][ny] == '#' && !vis[nx][ny]) {
                            vis[nx][ny] = 1;
                            q.push(make_pair(nx, ny));
                        }
                    }
                }
                Gate gt;
                gt.minr = minr; gt.maxr = maxr; gt.minc = minc; gt.maxc = maxc;
                gt.type = '?';
                for (int x = minr + 1; x < maxr; x++) {
                    for (int y = minc + 1; y < maxc; y++) {
                        char ch = g[x][y];
                        if (ch != ' ' && ch != '#') gt.type = ch;
                    }
                }
                gates.push_back(gt);
            }
        }
        // Map comp root -> value; gate output mapping comp -> (gateIdx, neg)
         // root -> list? Actually each comp driven by exactly one output (gate,neg)
        // We'll use arrays indexed by root id
        vector<int> gateOfComp(2 * N, -1);
        vector<char> negOfComp(2 * N, 0);
        vector<char> hasConst(2 * N, 0);
        vector<int> constVal(2 * N, 0);
        // Digits sources
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == '0' || g[r][c] == '1') {
                if (c + 1 < C && g[r][c+1] == '=') {
                    int comp = dsu.find(nodeH(r, c+1));
                    hasConst[comp] = 1;
                    constVal[comp] = g[r][c] - '0';
                }
            }
        }
        // Named outputs
        vector<pair<char,int> > outputs;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] >= 'A' && g[r][c] <= 'Z') {
                int comp = -1;
                if (c - 1 >= 0 && g[r][c-1] == '=') comp = dsu.find(nodeH(r, c-1));
                outputs.push_back(make_pair(g[r][c], comp));
            }
        }
        // Gate inputs and outputs
        for (int gi = 0; gi < (int)gates.size(); gi++) {
            Gate &gt = gates[gi];
            // inputs on left border col minc, rows minr..maxr
            for (int r = gt.minr; r <= gt.maxr; r++) {
                int c = gt.minc - 1;
                if (c < 0) continue;
                char ch = g[r][c];
                if (isWire(ch) && ch != 'x' && accepts(ch, 3)) {
                    int comp = dsu.find(nodeH(r, c));
                    gt.inComps.push_back(comp);
                }
            }
            // outputs on right border col maxc
            for (int r = gt.minr; r <= gt.maxr; r++) {
                int c = gt.maxc + 1;
                if (c >= C) continue;
                char ch = g[r][c];
                if (ch == 'o') {
                    int comp = dsu.find(nodeH(r, c));
                    gateOfComp[comp] = gi;
                    negOfComp[comp] = 1;
                    gt.outPorts.push_back(make_pair(comp, 1));
                } else if (isWire(ch) && ch != 'x' && accepts(ch, 2)) {
                    int comp = dsu.find(nodeH(r, c));
                    gateOfComp[comp] = gi;
                    negOfComp[comp] = 0;
                    gt.outPorts.push_back(make_pair(comp, 0));
                }
            }
        }
        // Evaluate with memoization per comp
        vector<int> compVal(2 * N, -1);
        vector<char> gateValComputed(gates.size(), 0);
        vector<int> gateVal(gates.size(), 0);
        function<int(int)> evalGate;
        function<int(int)> evalComp = [&](int comp) -> int {
            if (compVal[comp] != -1) return compVal[comp];
            int res = 0;
            if (hasConst[comp]) {
                res = constVal[comp];
            } else if (gateOfComp[comp] != -1) {
                int gi = gateOfComp[comp];
                int gv = evalGate(gi);
                res = gv ^ (negOfComp[comp] ? 1 : 0);
            } else {
                res = 0;
            }
            compVal[comp] = res;
            return res;
        };
        evalGate = [&](int gi) -> int {
            if (gateValComputed[gi]) return gateVal[gi];
            gateValComputed[gi] = 1;
            Gate &gt = gates[gi];
            int acc;
            if (gt.type == '&') {
                acc = 1;
                for (int comp : gt.inComps) if (evalComp(comp) == 0) acc = 0;
            } else if (gt.type == '1') {
                acc = 0;
                for (int comp : gt.inComps) if (evalComp(comp) == 1) acc = 1;
            } else { // '=' XOR
                acc = 0;
                for (int comp : gt.inComps) acc ^= evalComp(comp);
            }
            gateVal[gi] = acc;
            return acc;
        };
        sort(outputs.begin(), outputs.end());
        for (auto &pr : outputs) {
            char name = pr.first;
            int comp = pr.second;
            int val = (comp == -1) ? 0 : evalComp(comp);
            cout << name << '=' << val << '\n';
        }
        cout << '\n';
    };
    for (; li < lines.size(); li++) {
        string &line = lines[li];
        bool isStar = !line.empty();
        for (char ch : line) if (ch != '*') { isStar = false; break; }
        if (isStar) {
            if (prevStar) break;
            if (!pic.empty()) { process(pic); pic.clear(); }
            prevStar = true;
        } else {
            prevStar = false;
            if (pic.empty() && line.empty()) continue;
            pic.push_back(line);
        }
    }
    if (!pic.empty()) process(pic);
    return 0;
}
