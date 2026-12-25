#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) {
        char buf[1500];
        scanf("%s", buf);
        g[i] = buf;
    }
    int V = -1, Y = -1, T = -1;
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
        int id = i * M + j;
        if (g[i][j] == 'V') V = id;
        else if (g[i][j] == 'Y') Y = id;
        else if (g[i][j] == 'T') T = id;
    }
    const int NM = N * M;
    const int INF = 1e9;
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    vector<int> q(NM);
    // 1) Viking reachability distances through sea (anything not 'I').
    vector<int> dist(NM, -1);
    int head = 0, tail = 0;
    dist[V] = 0; q[tail++] = V;
    while (head < tail) {
        int id = q[head++];
        int x = id / M, y = id % M;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            int nid = nx * M + ny;
            if (g[nx][ny] == 'I' || dist[nid] != -1) continue;
            dist[nid] = dist[id] + 1;
            q[tail++] = nid;
        }
    }
    // 2) threat[p] = minimum distV among sea cells that see p along a row
    //    or column without islands between.
    vector<int> threat(NM, INF);
    // row segments
    for (int i = 0; i < N; i++) {
        int j = 0;
        while (j < M) {
            if (g[i][j] == 'I') { j++; continue; }
            int k = j, mn = INF;
            while (k < M && g[i][k] != 'I') {
                int id = i * M + k;
                if (dist[id] >= 0 && dist[id] < mn) mn = dist[id];
                k++;
            }
            for (int t = j; t < k; t++) {
                int id = i * M + t;
                if (mn < threat[id]) threat[id] = mn;
            }
            j = k;
        }
    }
    // column segments
    for (int j = 0; j < M; j++) {
        int i = 0;
        while (i < N) {
            if (g[i][j] == 'I') { i++; continue; }
            int k = i, mn = INF;
            while (k < N && g[k][j] != 'I') {
                int id = k * M + j;
                if (dist[id] >= 0 && dist[id] < mn) mn = dist[id];
                k++;
            }
            for (int t = i; t < k; t++) {
                int id = t * M + j;
                if (mn < threat[id]) threat[id] = mn;
            }
            i = k;
        }
    }
    // 3) Safe BFS for our ship: arriving at p after round t requires
    //    t < threat[p]. Waiting/revisiting only increases t, never helps.
    vector<int> arr(NM, -1);
    head = tail = 0;
    arr[Y] = 0; q[tail++] = Y;
    while (head < tail) {
        int id = q[head++];
        int x = id / M, y = id % M;
        int nd = arr[id] + 1;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            int nid = nx * M + ny;
            if (g[nx][ny] == 'I' || arr[nid] != -1) continue;
            if (nd < threat[nid]) {
                arr[nid] = nd;
                q[tail++] = nid;
            }
        }
    }
    puts(arr[T] >= 0 ? "YES" : "NO");
    return 0;
}
