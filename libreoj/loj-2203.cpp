#include <bits/stdc++.h>
using namespace std;

const int MAXN = 75 * 75 * 75;
const int MAXM = 2058000;

struct Edge { int to, nxt; } e[MAXM << 1];
int first[MAXN], cnt;

inline void add_edge(int f, int t) {
    e[++cnt].nxt = first[f];
    first[f] = cnt;
    e[cnt].to = t;
}

int tn;                 // cube side length
int dep[MAXN];          // beauty value, 0 means emitter
int ddn[MAXN];          // degree
int ll[10];             // emitter ids
int zl;                 // emitter count
int mmap[73][73][73];

struct zb { int x, y, z; } poi[MAXN];

int dirx[] = { 1, -1, 0, 0, 0, 0 };
int diry[] = { 0, 0, 1, -1, 0, 0 };
int dirz[] = { 0, 0, 0, 0, 1, -1 };

int vis[MAXN];
int dist[4][MAXN];
int di[4];
bool viss[MAXN];

inline void bfs(int id) {
    memset(viss, 0, sizeof(viss));
    queue<int> q;
    int from = di[id];
    viss[from] = true;
    q.push(from);
    while (!q.empty()) {
        int now = q.front(); q.pop();
        for (int i = first[now]; i; i = e[i].nxt) {
            int to = e[i].to;
            if (!viss[to]) {
                viss[to] = true;
                dist[id][to] = dist[id][now] + 1;
                q.push(to);
            }
        }
    }
}

inline int getans(int d, zb a) {
    int ans = 0;
    int x = a.x, y = a.y, z = a.z;
    while (x > 0 && x <= tn && y > 0 && y <= tn && z > 0 && z <= tn) {
        int id = mmap[x][y][z];
        if (!vis[id]++) ans += dep[id];
        x += dirx[d]; y += diry[d]; z += dirz[d];
    }
    return ans;
}

inline void delvis(int d, zb a) {
    int x = a.x, y = a.y, z = a.z;
    while (x > 0 && x <= tn && y > 0 && y <= tn && z > 0 && z <= tn) {
        vis[mmap[x][y][z]]--;
        x += dirx[d]; y += diry[d]; z += dirz[d];
    }
}

int bestMin = INT_MAX, bestMax = INT_MIN;

inline void dfs(int now, int ans) {
    if (now > zl) {
        bestMin = min(bestMin, ans);
        bestMax = max(bestMax, ans);
        return;
    }
    for (int i = 0; i < 6; ++i) {
        dfs(now + 1, ans + getans(i, poi[ll[now]]));
        delvis(i, poi[ll[now]]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> tn;
    int n = tn * tn * tn;
    string tmp;
    getline(cin, tmp);

    for (int i = 1; i <= n; ++i) {
        getline(cin, tmp);
        stringstream ss(tmp);
        ss >> dep[i];
        int aa;
        if (!dep[i]) {
            vis[i] = 1;
            ll[++zl] = i;
        }
        while (ss >> aa) {
            add_edge(i, aa);
            ddn[i]++;
        }
    }

    for (di[0] = 1; ddn[di[0]] > 3; ++di[0]);
    bfs(0);

    for (int i = 1; i <= n; ++i) {
        if (ddn[i] == 3 && dist[0][i] == ((tn - 1) << 1)) {
            di[1] = i;
            break;
        }
    }
    bfs(1);

    for (int i = 1; i <= n; ++i) {
        poi[i].z = (dist[0][i] + dist[1][i] - ((tn - 2) << 1)) >> 1;
        if (poi[i].z == tn && dist[0][i] == dist[1][i] && ddn[i] == 3)
            di[2] = i;
    }
    bfs(2);

    for (int i = 1; i <= n; ++i) {
        poi[i].x = (dist[0][i] + dist[2][i] - ((tn - 1) << 1)) >> 1;
        poi[i].y = dist[0][i] - poi[i].x - poi[i].z + 1;
        poi[i].x++;
        poi[i].y++;
        mmap[poi[i].x][poi[i].y][poi[i].z] = i;
    }

    dfs(1, 0);
    cout << bestMin << " " << bestMax << "\n";
    return 0;
}
