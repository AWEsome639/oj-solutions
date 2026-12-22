#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> g(n);
    for(int i = 0; i < n; ++i) {
        cin >> g[i];
    }
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            int cnt = 0;
            for(int d = 0; d < 4; ++d) {
                int ni = i + dx[d], nj = j + dy[d];
                if(ni >= 0 && ni < n && nj >= 0 && nj < n) {
                    if(g[ni][nj] == 'o') cnt++;
                }
            }
            if(cnt % 2 != 0) {
                cout << "NO\n";
                return 0;
            }
        }
    }
    cout << "YES\n";
    return 0;
}