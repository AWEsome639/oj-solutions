#include <cstdio>
#include <cstring>

static char grid[105][105];
static unsigned char unsafeCell[4][105][105];
static int dist[105][105][4];
static int queueBuf[105 * 105 * 4 + 10];

static const int dr[4] = {-1, 0, 1, 0};
static const int dc[4] = {0, 1, 0, -1};

int main() {
  int T;
  if (scanf("%d", &T) != 1) return 0;
  for (int tc = 1; tc <= T; ++tc) {
    int M, N;
    scanf("%d %d", &M, &N);
    for (int i = 0; i < M; ++i) scanf("%s", grid[i]);
    int sr = 0, sc = 0, gr = 0, gc = 0;
    for (int i = 0; i < M; ++i)
      for (int j = 0; j < N; ++j) {
        if (grid[i][j] == 'S') { sr = i; sc = j; }
        if (grid[i][j] == 'G') { gr = i; gc = j; }
      }
    memset(unsafeCell, 0, sizeof(unsafeCell));
    for (int i = 0; i < M; ++i)
      for (int j = 0; j < N; ++j) {
        char c = grid[i][j];
        int d0 = -1;
        if (c == '^') d0 = 0;
        else if (c == '>') d0 = 1;
        else if (c == 'v') d0 = 2;
        else if (c == '<') d0 = 3;
        if (d0 < 0) continue;
        for (int st = 0; st < 4; ++st) {
          int d = (d0 + st) % 4;
          int r = i + dr[d], co = j + dc[d];
          while (r >= 0 && r < M && co >= 0 && co < N && grid[r][co] != '#' &&
                 grid[r][co] != '^' && grid[r][co] != '>' && grid[r][co] != 'v' &&
                 grid[r][co] != '<') {
            unsafeCell[st][r][co] = 1;
            r += dr[d]; co += dc[d];
          }
        }
      }
    for (int i = 0; i < M; ++i)
      for (int j = 0; j < N; ++j)
        for (int k = 0; k < 4; ++k) dist[i][j][k] = -1;
    int head = 0, tail = 0;
    dist[sr][sc][0] = 0;
    queueBuf[tail++] = ((sr * N + sc) << 2) | 0;
    int answer = -1;
    while (head < tail) {
      int code = queueBuf[head++];
      int t = code & 3;
      int cell = code >> 2;
      int r = cell / N, c = cell % N;
      int dcur = dist[r][c][t];
      int nt = (t + 1) & 3;
      for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= M || nc < 0 || nc >= N) continue;
        char cc = grid[nr][nc];
        if (cc == '#' || cc == '^' || cc == '>' || cc == 'v' || cc == '<') continue;
        if (unsafeCell[nt][nr][nc]) continue;
        if (dist[nr][nc][nt] != -1) continue;
        dist[nr][nc][nt] = dcur + 1;
        if (nr == gr && nc == gc) { answer = dcur + 1; head = tail; break; }
        queueBuf[tail++] = ((nr * N + nc) << 2) | nt;
      }
    }
    if (answer < 0) printf("Case #%d: impossible\n", tc);
    else printf("Case #%d: %d\n", tc, answer);
  }
  return 0;
}
