#include <cstdio>
#include <cstring>

static int M, N;
static char g[205][205];
static int dist[3][205][205];

static const int dx[4] = {1, -1, 0, 0};
static const int dy[4] = {0, 0, 1, -1};

static void bfs(int idx, int sr, int sc) {
    static int qr[42000], qc[42000];
    int head = 0, tail = 0;
    for (int i = 0; i <= M + 1; ++i)
        for (int j = 0; j <= N + 1; ++j) dist[idx][i][j] = -1;
    dist[idx][sr][sc] = 0;
    qr[tail] = sr; qc[tail] = sc; ++tail;
    while (head < tail) {
        int r = qr[head], c = qc[head]; ++head;
        int d = dist[idx][r][c] + 1;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dx[k], nc = c + dy[k];
            if (nr < 0 || nr > M + 1 || nc < 0 || nc > N + 1) continue;
            if (g[nr][nc] == '#') continue;
            if (dist[idx][nr][nc] != -1) continue;
            dist[idx][nr][nc] = d;
            qr[tail] = nr; qc[tail] = nc; ++tail;
        }
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d %d", &M, &N);
        for (int i = 0; i <= M + 1; ++i)
            for (int j = 0; j <= N + 1; ++j) g[i][j] = '.';
        for (int i = 1; i <= M; ++i) scanf("%s", &g[i][1]);
        for (int i = 1; i <= M; ++i)
            for (int j = 1; j <= N; ++j)
                if (g[i][j] == '#') g[i][j] = '#';
        int hr[3], hc[3];
        for (int i = 1; i <= M; ++i)
            for (int j = 1; j <= N; ++j) {
                char ch = g[i][j];
                if (ch >= '1' && ch <= '3') { hr[ch - '1'] = i; hc[ch - '1'] = j; g[i][j] = '.'; }
            }
        for (int i = 0; i < 3; ++i) bfs(i, hr[i], hc[i]);
        int best = 1 << 30;
        for (int i = 0; i <= M + 1; ++i)
            for (int j = 0; j <= N + 1; ++j) {
                if (g[i][j] == '#') continue;
                int a = dist[0][i][j], b = dist[1][i][j], c = dist[2][i][j];
                if (a < 0 || b < 0 || c < 0) continue;
                int m = a > b ? a : b; if (c > m) m = c;
                if (m < best) best = m;
            }
        printf("%d\n", best);
    }
    return 0;
}
