#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int r, c, p;
    int caseNo = 1;
    
    while (cin >> r >> c >> p) {
        if (r == 0 && c == 0 && p == 0) break;
        
        vector<vector<string>> patterns(p, vector<string>(r));
        for (int i = 0; i < p; ++i) {
            for (int j = 0; j < r; ++j) {
                cin >> patterns[i][j];
            }
        }
        
        // BFS
        const int dr[5] = {0, -1, 1, 0, 0};
        const int dc[5] = {0, 0, 0, -1, 1};
        
        vector<vector<vector<int>>> dist(r, vector<vector<int>>(c, vector<int>(p, -1)));
        queue<tuple<int,int,int>> q;
        
        dist[0][0][0] = 0;
        q.push({0,0,0});
        
        int ans = -1;
        
        while (!q.empty()) {
            auto [x, y, t] = q.front();
            q.pop();
            
            int d = dist[x][y][t];
            
            if (x == r-1 && y == c-1) {
                ans = d;
                break;
            }
            
            int nt = (t + 1) % p;
            
            for (int k = 0; k < 5; ++k) {
                int nx = x + dr[k];
                int ny = y + dc[k];
                
                if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
                
                if (patterns[nt][nx][ny] == '1') continue;
                
                if (dist[nx][ny][nt] == -1) {
                    dist[nx][ny][nt] = d + 1;
                    q.push({nx, ny, nt});
                }
            }
        }
        
        cout << "Case " << caseNo << ": ";
        if (ans == -1) {
            cout << "Luke and Leia cannot escape.\n";
        } else {
            cout << "Luke and Leia can escape in " << ans << " steps.\n";
        }
        
        caseNo++;
    }
    
    return 0;
}
