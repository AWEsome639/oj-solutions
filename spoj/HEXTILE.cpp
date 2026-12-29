#include <bits/stdc++.h>
using namespace std;
struct State { int phase; bool eq; bool firstZero; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        int r;
        if (!(cin >> r)) break;
        if (r == 0) break;
        int c;
        cin >> c;
        vector<vector<char> > grid(r);
        for (int i = 0; i < r; i++) {
            int cnt = (i % 2 == 0) ? c : c + 1;
            grid[i].resize(cnt);
            for (int j = 0; j < cnt; j++) {
                string tok;
                cin >> tok;
                grid[i][j] = tok[0];
            }
        }
        int id[15][15];
        memset(id, -1, sizeof(id));
        vector<int> rid, rcol;
        vector<char> ch;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < (int)grid[i].size(); j++) {
                id[i][j] = (int)ch.size();
                rid.push_back(i);
                rcol.push_back(j);
                ch.push_back(grid[i][j]);
            }
        }
        int N = (int)ch.size();
        vector<vector<int> > adj(N);
        auto addEdge = [&](int a, int b) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        };
        for (int i = 0; i < r; i++) {
            for (int j = 0; j + 1 < (int)grid[i].size(); j++) addEdge(id[i][j], id[i][j+1]);
        }
        for (int i = 0; i + 1 < r; i++) {
            int shortRow, longRow;
            if (i % 2 == 0) { shortRow = i; longRow = i + 1; }
            else { longRow = i; shortRow = i + 1; }
            for (int j = 0; j < (int)grid[shortRow].size(); j++) {
                addEdge(id[shortRow][j], id[longRow][j]);
                addEdge(id[shortRow][j], id[longRow][j+1]);
            }
        }
        auto step = [&](State st, char cc, State &out) -> bool {
            if (cc == '=') {
                if (st.eq) return false;
                if (st.phase == 0) return false;
                out.eq = true;
                out.phase = 0;
                out.firstZero = false;
                return true;
            }
            if (cc >= '0' && cc <= '9') {
                if (st.phase == 0) {
                    out = st; out.phase = 1; out.firstZero = (cc == '0'); return true;
                } else if (st.phase == 1) {
                    if (st.firstZero) return false;
                    out = st; out.phase = 2; return true;
                } else {
                    return false;
                }
            }
            // operator
            if (cc == '+' || cc == '-' || cc == '*' || cc == '/') {
                if (st.phase == 1 || st.phase == 2) {
                    out = st; out.phase = 0; out.firstZero = false; return true;
                }
                return false;
            }
            return false;
        };
        auto evalSide = [&](const string &e, long long &val) -> bool {
            int L = (int)e.size();
            int p = 0;
            vector<long long> nums;
            vector<char> ops;
            while (p < L) {
                if (!isdigit(e[p])) return false;
                long long x = e[p] - '0'; p++;
                if (p < L && isdigit(e[p])) { x = x * 10 + (e[p] - '0'); p++; }
                nums.push_back(x);
                if (p < L) { ops.push_back(e[p]); p++; }
            }
            if (nums.empty() || (int)ops.size() + 1 != (int)nums.size()) return false;
            val = nums[0];
            for (int i = 0; i < (int)ops.size(); i++) {
                long long y = nums[i+1];
                char op = ops[i];
                if (op == '+') val += y;
                else if (op == '-') val -= y;
                else if (op == '*') val *= y;
                else if (op == '/') {
                    if (y == 0 || val % y != 0) return false;
                    val /= y;
                } else return false;
            }
            return true;
        };
        string answer, cur;
        cur.reserve(N);
        function<bool(int, int, State)> dfs = [&](int u, int mask, State st) -> bool {
            if (mask == (1 << N) - 1) {
                if (!st.eq || st.phase == 0) return false;
                // evaluate
                size_t eqpos = cur.find('=');
                if (eqpos == string::npos) return false;
                string L = cur.substr(0, eqpos), R = cur.substr(eqpos + 1);
                long long lv, rv;
                if (!evalSide(L, lv) || !evalSide(R, rv)) return false;
                if (lv == rv) { answer = cur; return true; }
                return false;
            }
            for (int v : adj[u]) {
                if (mask & (1 << v)) continue;
                State ns;
                if (!step(st, ch[v], ns)) continue;
                cur.push_back(ch[v]);
                if (dfs(v, mask | (1 << v), ns)) return true;
                cur.pop_back();
            }
            return false;
        };
        bool found = false;
        for (int s = 0; s < N && !found; s++) {
            State st{0, false, false};
            State ns;
            if (!step(st, ch[s], ns)) continue;
            cur.clear();
            cur.push_back(ch[s]);
            if (dfs(s, 1 << s, ns)) { found = true; break; }
        }
        if (found) cout << answer << "\n";
    }
    return 0;
}
