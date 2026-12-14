#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<string> g(N + 1);
    for (int i = 1; i <= N; i++) {
        string s;
        cin >> s;
        g[i] = " " + s;
    }
    vector<vector<int>> comp(N + 1, vector<int>(M + 1, 0));
    vector<vector<pair<int, int> > > cells;
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            if (g[i][j] != '#' || comp[i][j]) continue;
            int id = (int)cells.size();
            cells.push_back(vector<pair<int, int> >());
            queue<pair<int, int> > q;
            q.push(make_pair(i, j));
            comp[i][j] = id + 1;
            while (!q.empty()) {
                pair<int, int> cur = q.front();
                q.pop();
                int x = cur.first, y = cur.second;
                cells[id].push_back(make_pair(x, y));
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 1 || nx > N || ny < 1 || ny > M) continue;
                    if (g[nx][ny] != '#' || comp[nx][ny]) continue;
                    comp[nx][ny] = id + 1;
                    q.push(make_pair(nx, ny));
                }
            }
        }
    }

    int C = (int)cells.size();
    vector<int> order(C);
    for (int i = 0; i < C; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) {
        int ma = 0, mb = 0;
        for (auto p : cells[a]) ma = max(ma, p.first);
        for (auto p : cells[b]) mb = max(mb, p.first);
        return ma > mb; // bottom-most first
    });

    vector<string> out(N + 1, string(M + 1, '.'));
    // settled[row][col]: whether a settled cell occupies it
    vector<vector<char>> settled(N + 2, vector<char>(M + 1, 0));

    for (int oi = 0; oi < C; oi++) {
        int id = order[oi];
        map<int, int> maxRow;
        for (size_t t = 0; t < cells[id].size(); t++) {
            int x = cells[id][t].first, y = cells[id][t].second;
            maxRow[y] = max(maxRow[y], x);
        }
        int shift = N;
        for (map<int, int>::iterator it = maxRow.begin(); it != maxRow.end(); ++it) {
            int c = it->first, L = it->second;
            int space = N - L;
            for (int r = L + 1; r <= N; r++) {
                if (settled[r][c]) { space = r - L - 1; break; }
            }
            shift = min(shift, space);
        }
        if (shift < 0) shift = 0;
        for (size_t t = 0; t < cells[id].size(); t++) {
            int x = cells[id][t].first, y = cells[id][t].second;
            out[x + shift][y] = '#';
            settled[x + shift][y] = 1;
        }
    }

    for (int i = 1; i <= N; i++) {
        cout << out[i].substr(1) << "\n";
    }
    return 0;
}
// Time: O(NM), Memory: O(NM)
