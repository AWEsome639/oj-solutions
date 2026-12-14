#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int MAXN = 205;

int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

int n, m;
int dir[MAXN][MAXN];
int uid[MAXN][MAXN];
int vis[MAXN][MAXN];
bool cycle;

void dfs(int x, int y, int mark) {
    if (x < 1 || x > n || y < 1 || y > m) return;
    if (vis[x][y]) {
        if (vis[x][y] == mark) cycle = true;
        return;
    }
    vis[x][y] = mark;
    if (uid[x][y]) return; // arrow undecided: chain terminates here
    int nx = x + dx[dir[x][y]];
    int ny = y + dy[dir[x][y]];
    dfs(nx, ny, mark);
}

long long modPow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        vector<pair<int, int> > unk;
        unk.push_back(make_pair(0, 0));
        for (int i = 1; i <= n; i++) {
            string s;
            cin >> s;
            for (int j = 1; j <= m; j++) {
                char c = s[j - 1];
                uid[i][j] = 0;
                vis[i][j] = 0;
                if (c == 'U') dir[i][j] = 3;
                else if (c == 'D') dir[i][j] = 2;
                else if (c == 'L') dir[i][j] = 1;
                else if (c == 'R') dir[i][j] = 0;
                else {
                    uid[i][j] = (int)unk.size();
                    unk.push_back(make_pair(i, j));
                }
            }
        }
        cycle = false;
        int mark = 0;
        for (int i = 1; i <= n && !cycle; i++) {
            for (int j = 1; j <= m && !cycle; j++) {
                if (uid[i][j] == 0) {
                    mark++;
                    dfs(i, j, mark);
                }
            }
        }
        if (cycle) {
            cout << 0 << "\n";
            continue;
        }
        int k = (int)unk.size() - 1;
        int root = k + 1;
        vector<vector<long long> > a(k + 2, vector<long long>(k + 2, 0));
        auto insert = [&](int u, int v) {
            a[v][v]++;
            a[u][v]--;
        };
        for (int i = 1; i <= k; i++) {
            int x = unk[i].first, y = unk[i].second;
            for (int d = 0; d < 4; d++) {
                int X = x + dx[d], Y = y + dy[d];
                bool found = false;
                while (X >= 1 && X <= n && Y >= 1 && Y <= m) {
                    if (uid[X][Y]) {
                        if (uid[X][Y] != i) insert(uid[X][Y], i);
                        found = true;
                        break;
                    }
                    int nx = X + dx[dir[X][Y]];
                    int ny = Y + dy[dir[X][Y]];
                    X = nx;
                    Y = ny;
                }
                if (!found) insert(root, i);
            }
        }
        // determinant of Laplacian with root row/col removed (k unknowns)
        bool rev = false;
        for (int i = 1; i <= k; i++) {
            int r = i;
            for (int j = i + 1; j <= k; j++) {
                if (a[j][i] > a[r][i]) r = j;
            }
            if (r != i) {
                swap(a[i], a[r]);
                rev = !rev;
            }
            long long inv = modPow((a[i][i] % MOD + MOD) % MOD, MOD - 2);
            for (int j = i + 1; j <= k; j++) {
                long long f = a[j][i] * inv % MOD;
                for (int l = i; l <= k; l++) {
                    a[j][l] = (a[j][l] - f * a[i][l] % MOD + MOD) % MOD;
                }
            }
        }
        long long ans = rev ? MOD - 1 : 1;
        for (int i = 1; i <= k; i++) ans = ans * ((a[i][i] % MOD + MOD) % MOD) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(T * k^3), Memory: O(k^2)
